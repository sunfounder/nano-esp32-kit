/*
  ai_client.h - one text question to a chat model, one text answer back
  SunFounder IoT & AI STARTER KIT with Arduino Nano ESP32

  The provider lives in four lines below. They are written for DeepSeek, which speaks the
  OpenAI chat format, so switching provider is a change of three strings - not of code:

      DeepSeek   api.deepseek.com            /chat/completions       deepseek-chat
      OpenAI     api.openai.com              /v1/chat/completions    gpt-4o-mini
      local      your.lan.address:11434      /v1/chat/completions    qwen2.5

  The reply is parsed with ArduinoJson, so an answer that contains quotes, newlines or
  non-English characters comes out exactly as the model wrote it. The same parser reads the
  token counts, which is the only way to see what a question cost.

  The key is yours and it is not free: every question costs a fraction of a cent, and it is
  stored in the board's flash. Never put a key in a repository other people can read.

  Library : ArduinoJson (Library Manager, by Benoit Blanchon)
*/
#pragma once

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// ---------------------------------------------------------------- YOUR SETTINGS
// Nothing in this file is meant to be edited. Everything a student changes is defined in the
// sketch, above the line "#include \"ai_client.h\"". That split is deliberate: this file is
// copied from 07_llm/common by tools\sync_headers.ps1, so an edit made here would be
// overwritten the next time the headers are synced - and the student would lose a key without
// ever changing anything.
//
// Required, defined in the sketch:
//   WIFI_SSID, WIFI_PASS, AI_KEY, AI_MODEL
//   VISION_KEY, VISION_MODEL          (only by sketches that send pictures)
//
// The sketch may also override AI_MAX_TOKENS and AI_TIMEOUT_MS.
#ifndef WIFI_SSID
#error "define WIFI_SSID in your sketch, before #include \"ai_client.h\""
#endif
#ifndef WIFI_PASS
#error "define WIFI_PASS in your sketch, before #include \"ai_client.h\""
#endif
// The text model. Optional: a sketch that only sends pictures never calls aiAsk(), so it gets
// empty defaults and aiAsk() refuses at run time with a readable message instead of failing
// to compile. A sketch that does ask defines all three in its OWN SETTINGS block.
#ifndef AI_KEY
#define AI_KEY   ""
#define AI_NO_TEXT_PROVIDED
#endif
#ifndef AI_MODEL
#define AI_MODEL ""
#define AI_NO_TEXT_PROVIDED
#endif
#ifndef AI_PATH
#define AI_PATH  ""
#define AI_NO_TEXT_PROVIDED
#endif

#ifndef AI_MAX_TOKENS
#define AI_MAX_TOKENS 300
#endif
#ifndef AI_TIMEOUT_MS
#define AI_TIMEOUT_MS 30000
#endif

static bool aiWifiUp = false;

inline bool aiWifi() {
  if (WiFi.status() == WL_CONNECTED) { aiWifiUp = true; return true; }

  Serial.printf("joining %s", WIFI_SSID);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  uint32_t start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 20000) {
    delay(500);
    Serial.print('.');
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("no Wi-Fi - check the name, the password and that it is 2.4 GHz");
    aiWifiUp = false;
    return false;
  }
  Serial.printf("connected, address %s\n", WiFi.localIP().toString().c_str());
  aiWifiUp = true;
  return true;
}

// ------------------------------------------------------------------ the question
struct AiAnswer {
  bool   ok;
  String text;          // the model's answer, ready to print
  String error;         // what went wrong, when ok is false
  int    status;        // HTTP status, 0 when no request was made
  long   promptTokens;
  long   replyTokens;
  long   totalTokens;
};

inline AiAnswer aiAsk(const String &prompt) {
  AiAnswer answer;
  answer.ok = false;
  answer.status = 0;
  answer.promptTokens = answer.replyTokens = answer.totalTokens = 0;

#ifdef AI_NO_TEXT_PROVIDED
  answer.error = "this sketch asks a text model: define AI_KEY, AI_MODEL and AI_PATH in the "
                 "YOUR SETTINGS block at the top of the sketch";
  return answer;
#endif

  if (!aiWifi()) {
    answer.error = "no Wi-Fi";
    return answer;
  }

  WiFiClientSecure client;
  client.setInsecure();               // no certificate store on this board; see the lesson note

  HTTPClient http;
  http.setTimeout(AI_TIMEOUT_MS);
  http.setReuse(false);

  if (!http.begin(client, AI_PATH)) {
    answer.error = "cannot open a connection";
    return answer;
  }

  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", String("Bearer ") + AI_KEY);

  // Ask for HTTP/1.0. The API answers a normal request with a chunked body and no
  // Content-Length, and this core's getString() returns an empty string for that. HTTP/1.0 has
  // no chunked encoding, so the whole body arrives and the parser can read it. Without this
  // line, a perfectly good answer shows up as "empty reply (content-length -1)".
  http.useHTTP10(true);

  // Build the request body with the same parser that will read the reply: no hand-escaped
  // strings, and a prompt containing quotes is handled for free.
  JsonDocument request;
  request["model"] = AI_MODEL;
  request["max_tokens"] = AI_MAX_TOKENS;

  JsonArray messages = request["messages"].to<JsonArray>();
  JsonObject message = messages.add<JsonObject>();
  message["role"] = "user";
  message["content"] = prompt;

  String body;
  serializeJson(request, body);

  answer.status = http.POST(body);
  if (answer.status <= 0) {
    answer.error = String("request failed: ") + http.errorToString(answer.status);
    http.end();
    return answer;
  }

  String raw = http.getString();
  int size = http.getSize();
  http.end();

  // When the body is empty there is nothing to parse, and the reason is always one of two:
  // the server sent no body, or the reply came back chunked and the read produced nothing.
  // Both are visible only if the numbers are printed, so they are printed here.
  if (raw.length() == 0) {
    answer.error = String("empty reply (HTTP ") + answer.status +
                   ", content-length " + size + ") - the server sent no body";
    return answer;
  }

  if (answer.status != 200) {
    answer.error = String("server said ") + answer.status;
    JsonDocument problem;
    if (!deserializeJson(problem, raw)) {
      const char *detail = problem["error"]["message"] | "";
      if (detail[0]) answer.error += String(" - ") + detail;
    }
    return answer;
  }

  JsonDocument reply;
  DeserializationError err = deserializeJson(reply, raw);
  if (err) {
    answer.error = String("cannot read the reply: ") + err.c_str() +
                   " (" + raw.length() + " bytes)";
    Serial.print("first 200 bytes of the reply: ");
    Serial.println(raw.substring(0, 200));
    return answer;
  }

  const char *content = reply["choices"][0]["message"]["content"] | "";
  if (content[0] == 0) {
    answer.error = "the reply has no content";
    return answer;
  }

  answer.text = content;
  answer.promptTokens = reply["usage"]["prompt_tokens"] | 0;
  answer.replyTokens  = reply["usage"]["completion_tokens"] | 0;
  answer.totalTokens  = reply["usage"]["total_tokens"] | 0;
  answer.ok = true;
  return answer;
}

// ============================================================ pictures
// A text model cannot look at a picture, so aiAskImage() uses VISION_KEY / VISION_MODEL /
// VISION_PATH. They are optional: when a sketch does not define them they fall back to the
// text model, which is correct for a provider like OpenAI whose gpt-4o-mini does both.
// A provider that offers both text and pictures (gpt-4o-mini, for example) needs no separate
// vision settings: the three lines for the text model are reused. A provider that separates
// them - or a student who wants a cheaper text model and a better vision model - can define
// VISION_KEY / VISION_MODEL / VISION_PATH and those win.
#ifndef VISION_KEY
#define VISION_KEY AI_KEY
#endif
#ifndef VISION_MODEL
#define VISION_MODEL AI_MODEL
#endif
#ifndef VISION_PATH
#define VISION_PATH AI_PATH
#endif
#ifdef AI_NO_TEXT_PROVIDED
#define AI_NO_VISION_PROVIDED
#endif

// A JPEG is binary and JSON is text; base64 turns every three bytes into four printable
// characters, which is why a picture travels as one very long line of letters.
inline String aiBase64(const uint8_t *data, size_t length) {
  static const char table[] =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  String out;
  out.reserve((length + 2) / 3 * 4);
  for (size_t i = 0; i < length; i += 3) {
    uint32_t n = (uint32_t)data[i] << 16;
    if (i + 1 < length) n |= (uint32_t)data[i + 1] << 8;
    if (i + 2 < length) n |= (uint32_t)data[i + 2];
    out += table[(n >> 18) & 63];
    out += table[(n >> 12) & 63];
    out += (i + 1 < length) ? table[(n >> 6) & 63] : '=';
    out += (i + 2 < length) ? table[n & 63] : '=';
  }
  return out;
}

// Read a file from the card into memory. The card is already mounted by card_setup.h, so this
// is plain C - and it is here, not in the sketch, because its only purpose is to feed the
// request below.
inline bool aiReadFile(const char *path, uint8_t **out, size_t *outLength) {
  FILE *file = fopen(path, "rb");
  if (file == nullptr) return false;

  fseek(file, 0, SEEK_END);
  long size = ftell(file);
  fseek(file, 0, SEEK_SET);
  if (size <= 0 || size > 200000) { fclose(file); return false; }

  uint8_t *buffer = (uint8_t *)malloc((size_t)size);
  if (buffer == nullptr) { fclose(file); return false; }

  size_t got = fread(buffer, 1, (size_t)size, file);
  fclose(file);
  if (got != (size_t)size) { free(buffer); return false; }

  *out = buffer;
  *outLength = got;
  return true;
}

// One picture, one question, one answer. Same transport as aiAsk(), different body: here
// "content" is a list with a text part and an image part.
inline AiAnswer aiAskImage(const String &prompt, const uint8_t *jpeg, size_t length) {
  AiAnswer answer;
  answer.ok = false;
  answer.status = 0;
  answer.promptTokens = answer.replyTokens = answer.totalTokens = 0;

#ifdef AI_NO_VISION_PROVIDED
  answer.error = "this sketch sends a picture: define VISION_KEY, VISION_MODEL and VISION_PATH "
                 "in the sketch, above #include \"ai_client.h\"";
  return answer;
#endif

  if (!aiWifi()) {
    answer.error = "no Wi-Fi";
    return answer;
  }

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.setTimeout(60000);                 // a picture takes longer than a sentence
  if (!http.begin(client, VISION_PATH)) {
    answer.error = "cannot open a connection";
    return answer;
  }

  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", String("Bearer ") + VISION_KEY);
  http.useHTTP10(true);                   // no chunked body, so getString() can read it

  JsonDocument request;
  request["model"] = VISION_MODEL;
  request["max_tokens"] = 200;

  JsonArray messages = request["messages"].to<JsonArray>();
  JsonObject message = messages.add<JsonObject>();
  message["role"] = "user";

  JsonArray content = message["content"].to<JsonArray>();

  JsonObject textPart = content.add<JsonObject>();
  textPart["type"] = "text";
  textPart["text"] = prompt;

  JsonObject imagePart = content.add<JsonObject>();
  imagePart["type"] = "image_url";
  imagePart["image_url"]["url"] = String("data:image/jpeg;base64,") + aiBase64(jpeg, length);

  String body;
  serializeJson(request, body);

  answer.status = http.POST(body);
  if (answer.status <= 0) {
    answer.error = String("request failed: ") + http.errorToString(answer.status);
    http.end();
    return answer;
  }

  String raw = http.getString();
  int size = http.getSize();
  http.end();

  if (raw.length() == 0) {
    answer.error = String("empty reply (HTTP ") + answer.status +
                   ", content-length " + size + ")";
    return answer;
  }
  if (answer.status != 200) {
    answer.error = String("server said ") + answer.status;
    JsonDocument problem;
    if (!deserializeJson(problem, raw)) {
      const char *detail = problem["error"]["message"] | "";
      if (detail[0]) answer.error += String(" - ") + detail;
    }
    return answer;
  }

  JsonDocument reply;
  DeserializationError err = deserializeJson(reply, raw);
  if (err) {
    answer.error = String("cannot read the reply: ") + err.c_str();
    return answer;
  }

  const char *content_out = reply["choices"][0]["message"]["content"] | "";
  if (content_out[0] == 0) {
    answer.error = "the reply has no content";
    return answer;
  }

  answer.text = content_out;
  answer.totalTokens = reply["usage"]["total_tokens"] | 0;
  answer.ok = true;
  return answer;
}

// ============================================================ tools
// A "tool" is a function the model is allowed to *ask for*. It cannot run anything: it returns
// a name and a set of arguments, and the caller decides what to do with them. That single
// sentence is the difference between a chatbot and an agent, and it is why this file ends here -
// running the tool is the sketch's job, in the lesson that follows.
//
// The tool list is JSON written by the sketch, so ai_client.h still knows nothing about pins,
// sensors or cameras.
struct AiToolCall {
  bool   present;
  String name;
  String arguments;      // the JSON object the model proposed, as text
  String id;             // matches the tool result to the request that asked for it
};

// One question, one answer, with tools available. No history and no loop - this is the smallest
// agent call. It is a thin wrapper on purpose: every request in this file goes through
// aiPostMessages(), so there is a single implementation to fix when something breaks.
inline AiAnswer aiPostMessages(const String &messagesJson, const String &toolsJson,
                               AiToolCall *call);          // defined further down

inline AiAnswer aiAskTools(const String &prompt, const String &toolsJson, AiToolCall *call) {
  JsonDocument doc;
  JsonArray list = doc.to<JsonArray>();
  JsonObject message = list.add<JsonObject>();
  message["role"] = "user";
  message["content"] = prompt;

  String messagesJson;
  serializeJson(list, messagesJson);

  return aiPostMessages(messagesJson, toolsJson, call);
}

// ============================================================ one round of a loop
// aiAskTools() sends one question and forgets everything. An agent needs the opposite: the
// conversation grows by one tool result each round, and the whole thing is sent again. So this
// call takes the message array **as text** - the sketch owns it, appends to it, and decides when
// to stop. ai_client.h stays a transport and holds no state at all.
inline AiAnswer aiPostMessages(const String &messagesJson, const String &toolsJson,
                               AiToolCall *call) {
  call->present = false;
  call->name = "";
  call->arguments = "";

  AiAnswer answer;
  answer.ok = false;
  answer.status = 0;
  answer.promptTokens = answer.replyTokens = answer.totalTokens = 0;

#ifdef AI_NO_TEXT_PROVIDED
  answer.error = "define AI_KEY, AI_MODEL and AI_PATH at the top of the sketch";
  return answer;
#endif
  if (!aiWifi()) {
    answer.error = "no Wi-Fi";
    return answer;
  }

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.setTimeout(AI_TIMEOUT_MS);
  http.setReuse(false);
  if (!http.begin(client, AI_PATH)) {
    answer.error = "cannot open a connection";
    return answer;
  }

  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", String("Bearer ") + AI_KEY);
  http.useHTTP10(true);

  JsonDocument request;
  request["model"] = AI_MODEL;
  request["max_tokens"] = AI_MAX_TOKENS;

  JsonDocument msgDoc;
  if (deserializeJson(msgDoc, messagesJson)) {
    answer.error = "the message list is not valid JSON";
    http.end();
    return answer;
  }
  request["messages"] = msgDoc.as<JsonArray>();

  if (toolsJson.length() > 0) {
    // an empty list means "this is just a conversation": no tools, and no tool_choice either
    JsonDocument toolDoc;
    if (deserializeJson(toolDoc, toolsJson)) {
      answer.error = "the tool list is not valid JSON";
      http.end();
      return answer;
    }
    request["tools"] = toolDoc.as<JsonArray>();
    request["tool_choice"] = "auto";
  }

  String body;
  serializeJson(request, body);

  answer.status = http.POST(body);
  if (answer.status <= 0) {
    answer.error = String("request failed: ") + http.errorToString(answer.status);
    http.end();
    return answer;
  }

  String raw = http.getString();
  int size = http.getSize();
  http.end();

  if (raw.length() == 0) {
    answer.error = String("empty reply (HTTP ") + answer.status + ", content-length " +
                   size + ")";
    return answer;
  }
  if (answer.status != 200) {
    answer.error = String("server said ") + answer.status;
    JsonDocument problem;
    if (!deserializeJson(problem, raw)) {
      const char *detail = problem["error"]["message"] | "";
      if (detail[0]) answer.error += String(" - ") + detail;
    }
    return answer;
  }

  JsonDocument reply;
  DeserializationError err = deserializeJson(reply, raw);
  if (err) {
    answer.error = String("cannot read the reply: ") + err.c_str();
    return answer;
  }

  answer.totalTokens = reply["usage"]["total_tokens"] | 0;
  JsonObject message = reply["choices"][0]["message"];
  JsonArray calls = message["tool_calls"];

  if (!calls.isNull() && calls.size() > 0) {
    call->present = true;
    call->name = String((const char *)(calls[0]["function"]["name"] | ""));
    call->arguments = String((const char *)(calls[0]["function"]["arguments"] | ""));
    call->id = String((const char *)(calls[0]["id"] | ""));
    answer.text = "wants to call " + call->name;
    answer.ok = true;
    return answer;
  }

  const char *content = message["content"] | "";
  answer.text = content;
  answer.ok = content[0] != 0;
  if (!answer.ok) answer.error = "no content and no tool call in the reply";
  return answer;
}

// A plain conversation. Same transport, same message list, no tools - so the model can only talk.
// Use this when the memory is the point and the hands are not.
inline AiAnswer aiChat(const String &messagesJson) {
  AiToolCall unused;
  return aiPostMessages(messagesJson, "", &unused);
}

// An agent round: the model may answer, or it may ask for one of the tools the sketch described.
inline AiAnswer aiToolRound(const String &messagesJson, const String &toolsJson,
                            AiToolCall *call) {
  return aiPostMessages(messagesJson, toolsJson, call);
}
