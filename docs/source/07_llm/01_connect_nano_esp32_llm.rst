.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

01 Connect to a Language Model
==============================

In previous lessons you connected the Nano ESP32 to the internet and exchanged data with online
services. This chapter uses those same networking skills for something new: artificial intelligence.

In this lesson you will connect the Nano ESP32 to a **large language model (LLM)**. You type a question
in the Serial Monitor, the board sends it to an AI service, and the generated answer is displayed.

The language model does **not** run on the Nano ESP32. The board communicates with a model server
through an **API**: it sends a request over HTTPS and receives a response in JSON format. Your board
supplies the network connection, the request and the parsing; the model supplies the answer.

You will also see how a **system prompt** shapes the behaviour of the model, and how **tokens** relate
to the cost of a request.

**What you will learn**

#. Connect the Nano ESP32 to a language model through an API.
#. Build and send a JSON request over HTTPS.
#. Parse the JSON response and extract the generated answer.
#. Customise the model's behaviour using a system prompt.
#. Understand token usage, and how it relates to API costs.

By the end of this lesson you will have a question-and-answer system running on the Nano ESP32, which
is the foundation for the AI projects in the rest of the chapter.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 and a USB cable
* a 2.4 GHz Wi-Fi network
* an API key for a chat model - see the next section

The Camera Extension Board is **not** needed for this lesson: it uses no camera and no display, so the
Nano ESP32 on its own is enough. Leave the expansion board switched off if it is attached.

**Getting an API key**

A model runs on a company's servers, and your board is allowed to reach it with a key. The key is not
free, and it is not the same thing as a ChatGPT subscription: it is billed separately, by usage.

*OpenAI*

#. Go to `platform.openai.com <https://platform.openai.com/api-keys>`_ and sign in. Open the **API
   keys** page and click **Create new secret key**.

   .. figure:: img/llm_openai_create.png
      :width: 90%
      :align: center

#. Give the key a name, then click **Create secret key**.

   .. figure:: img/llm_openai_create_confirm.png
      :width: 90%
      :align: center

#. Copy the key immediately. It is shown once, and a lost key cannot be recovered - only replaced.

   .. figure:: img/llm_openai_copy.png
      :width: 90%
      :align: center

#. Open the **Billing** page and add a small amount of credit. An account without credit answers with
   an error, which looks like a broken sketch.

   .. figure:: img/llm_openai_billing.png
      :width: 90%
      :align: center

*DeepSeek*

Create an account at `platform.deepseek.com <https://platform.deepseek.com/>`_, open **API keys**, and
create a key in the same way. DeepSeek's endpoint follows the same format, so the sketch works
unchanged - only the three ``AI_`` settings differ.

.. note::

   Prices differ per provider and per model, and they change. Both providers publish a pricing page;
   read it before leaving a board running for a week. The token counter printed by this sketch is the
   number that pricing is based on.

**Configuring the sketch**

Open ``nanoesp32code/07_llm/01_connect_nano_esp32_llm/01_connect_nano_esp32_llm.ino`` and fill in the
settings at the top:

* ``WIFI_SSID`` - the name of your 2.4 GHz network
* ``WIFI_PASS`` - its password
* ``AI_KEY`` - the API key provided by your chosen AI service
* ``AI_MODEL`` - the model name, ``gpt-4o-mini`` by default
* ``AI_PATH`` - the endpoint of the API

.. warning::

   Keep the key private. Do not publish screenshots that contain it, do not commit the sketch to a
   public repository, and do not paste it into a chat window. Anyone who holds the key can spend your
   credit. If a key is exposed, revoke it in the provider's console and create a new one; the old key
   stops working immediately.

.. note::

   This example uses the OpenAI Chat Completions format. Other providers, such as DeepSeek, offer a
   compatible endpoint. When switching provider, make sure ``AI_KEY``, ``AI_MODEL`` and ``AI_PATH``
   all match what that provider documents - changing only the model is enough when you stay with the
   same provider, but not when you move to another one.

**The system prompt**

Below the settings is one more line, ``SYSTEM_PROMPT``:

.. code-block:: text

   You are a helper for a student learning electronics with an Arduino Nano ESP32. Answer in at most
   three short sentences, in plain language, without code unless asked.

A **system prompt** is an instruction that guides how the model responds: its role, its style, and the
level of detail it should aim for. This one asks the model to act as an electronics tutor and to keep
answers short and beginner-friendly.

Leave it unchanged for this lesson. Section 3 uses it for an experiment.

**Running the project**

#. Switch the Camera Extension Board **off**, if one is attached.
#. Upload the sketch to the Nano ESP32.
#. Switch the expansion board **on** (if used), then press **RESET**.
#. Open the **Serial Monitor** in the Arduino IDE and set the baud rate to **115200**.
#. Wait for the board to join the network and print the endpoint and the model.
#. Set the line ending to **Newline**, type ``What is a GPIO pin?``, and press Enter.

The sketch reads a whole line, so the line ending has to be Newline (or Both NL & CR), not "No line
ending" - otherwise nothing is sent.

**Expected result**

The question and the generated answer appear in the Serial Monitor, followed by the round-trip time and
the token counts:

.. code-block:: text

   connected, address 192.168.1.42
   endpoint: https://api.openai.com/v1/chat/completions
   model:    gpt-4o-mini
   type a question and press Enter

   you:  What is a GPIO pin?
   ai:   A GPIO pin is a pin on a microcontroller that can be configured as an input or an output.
         As an input it reads a signal such as a button; as an output it drives a device such as an
         LED. Almost every sensor in this kit is connected through GPIO pins.
         1840 ms, 148 tokens (52 in, 96 out)

The time and the token counts vary with your network, the model, and the question - treat these numbers
as an example, not as a target.

**About tokens**

A **token** is a small unit of text that a language model processes. It may be a word, part of a word,
or a punctuation mark.

* **Input tokens** - everything sent in the request: the system prompt and your question.
* **Output tokens** - the text the model generates.
* **Total tokens** - input plus output, which is what most providers bill.

Longer instructions and longer answers both cost more, and the same question can produce different
answers - and different output token counts - on two different runs.

2. Code
-------

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi  ->  print the endpoint and the model
   loop      ->  read a line from the Serial Monitor
             ->  build a list of two messages: system, then user
             ->  POST it as JSON over HTTPS
             ->  print the answer, the time it took, and the tokens it cost

**The request body**

The request is a list of messages, and the sketch builds it with two entries - instructions first,
question second:

.. code:: cpp

   JsonDocument list;
   JsonArray messages = list.to<JsonArray>();

   JsonObject system = messages.add<JsonObject>();
   system["role"] = "system";
   system["content"] = SYSTEM_PROMPT;

   JsonObject user = messages.add<JsonObject>();
   user["role"] = "user";
   user["content"] = question;

   String request;
   serializeJson(messages, request);
   AiAnswer answer = aiChat(request);

``aiChat()`` adds the model name, the token limit, the HTTPS transport and the JSON parsing. What is
asked is decided entirely by the array above.

**The system prompt in the request**

The two sentences from the Setup section arrive as the first entry of that list, with
``"role": "system"``. Two properties are worth remembering, because the rest of the chapter depends on
them:

* **It is sent with every request.** The model has no memory between calls, so the instruction has to
  travel with each one, and it is counted in the input tokens every time.
* **It is the cheapest place to change behaviour.** Same key, same model, same endpoint: a different
  first message gives a different assistant, without one line of logic changing. Lesson 03 uses it to
  describe the tools the model may call; lesson 07 turns it into a policy.

A system prompt *guides* the answer; it does not guarantee it. The hard limit on the length of an answer
is a separate setting, ``max_tokens``, and the model stops there whether or not the sentence is
finished.

**The reply**

The answer is not a field of its own; it is one more message, at the end of the list the server returns:

.. code:: cpp

   JsonDocument reply;
   deserializeJson(reply, raw);
   const char *content = reply["choices"][0]["message"]["content"];

``choices[0]`` because a provider may return several alternatives - this sketch asks for one.
``usage.total_tokens`` is what the request consumed, and it is printed under every answer.

**Reading the reply at all**

One line in front of the request decides whether there is a reply to parse:

.. code:: cpp

   http.useHTTP10(true);          // ask for a plain body, not a chunked one

Without it the same request succeeds on the wire and returns an empty string to the sketch, which is
indistinguishable from a failure. The answer is then read with ``getString()`` and parsed with
ArduinoJson, as above.

The sketch reads two fields of the reply and prints both: the text in
``choices[0].message.content``, and the cost in ``usage.total_tokens``. A program can do something else
with the same field - compare it, store it, or act on it:

.. code:: cpp

   if (answer.text.indexOf("dark") >= 0) { digitalWrite(LED_BUILTIN, HIGH); }

The field does not change; only what you do with it does.

.. literalinclude:: ../_code/07_llm/01_connect_nano_esp32_llm/01_connect_nano_esp32_llm.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - ask "What is a GPIO pin?"
        - several sentences generated for this question, not retrieved from a fixed answer
    *   - ask "What colour is the LED in front of me?"
        - a guess, or an admission that it cannot know: it has never seen your desk
    *   - ask the same question twice
        - two different answers, and possibly different output token counts
    *   - ask for something very long
        - it stops at ``AI_MAX_TOKENS``, sometimes mid-sentence: that is the hard limit
    *   - comment out ``useHTTP10(true)``
        - ``problem: empty reply (HTTP 200, content-length -1)`` - the trap, on purpose

**Try it yourself: changing the system prompt**

Ask the same question - ``What is a GPIO pin?`` - with each of these system prompts in turn. Nothing
else changes: same key, same model, same sketch.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - *You are an electronics teacher. Explain concepts in simple language.*
        - an explanation aimed at a beginner
    *   - *Answer every question in one short sentence.*
        - a noticeably shorter answer, and fewer output tokens
    *   - *You are an Arduino programming assistant. Include a simple code example when appropriate.*
        - an answer that leans towards code, and is longer

**Think about it.** Which of the three changed the *style*, which changed the *length*, and which
changed the *token count*? Did any of them change the facts in the answer?

**Further exercise.** Ask a question, then a follow-up that depends on it, such as *and what is the
second one used for?* The model does not know what you asked a moment ago: each request contains only
the system prompt and the current question. Lesson 04 fixes that.

4. Troubleshooting
------------------

**``problem: … (HTTP 401)``**
 * *Cause:* the key is wrong, revoked, or belongs to a different provider.
 * *Solution:* copy the key again from the provider's console; ``AI_KEY``, ``AI_MODEL`` and
   ``AI_PATH`` must all come from the same provider.

**``problem: … (HTTP 429)``**
 * *Cause:* the account has no credit, or the request rate is too high.
 * *Solution:* check the billing page; a new account usually needs a small top-up before the API works.

**``empty reply (HTTP 200, content-length -1)``**
 * *Cause:* a chunked body that this core's ``getString()`` cannot read.
 * *Solution:* ``http.useHTTP10(true)``, which ``ai_client.h`` already sets.

**``problem: request failed: connection refused``**
 * *Cause:* the endpoint could not be reached at all - wrong host, or a network that blocks it.
 * *Solution:* check that the same network reaches the provider from a laptop before changing code.

**The answer stops in the middle of a sentence.**
 * *Cause:* ``AI_MAX_TOKENS`` was reached. It is a hard limit, not a suggestion.
 * *Solution:* raise it, and expect the cost to rise with it.

**Nothing is sent when Enter is pressed.**
 * *Cause:* the Serial Monitor line ending is set to "No line ending", so the sketch never sees the end
   of the line.
 * *Solution:* set it to **Newline**.

5. Summary
----------

* The model runs on a server; the board sends a JSON request over HTTPS and parses the JSON reply.
* A request is a list of messages - a system instruction and the question.
* The system prompt shapes role, style and length, and it is sent with every request.
* Tokens are the unit of billing: input, output, and their total.
* Nothing is remembered between two requests; that is what lesson 04 changes.

Lesson 02 puts a measurement from the board into the question, because the model cannot see the room.
