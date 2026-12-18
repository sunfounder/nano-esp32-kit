.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

05 Camera Photos on Telegram
============================

So far you have used Telegram to exchange text messages with your Nano ESP32. But what if you could
also see what your device sees?

In this lesson you will turn your Nano ESP32 into a remotely controlled camera. Simply send the
``/photo`` command to your Telegram bot, and the board will capture a photograph and send it directly
to your chat. As long as both your phone and the board are connected to the internet, you can request
a picture from anywhere.

Sending an image, however, is more challenging than sending a text message. Camera images can consume
a significant amount of memory, especially when the board also needs to maintain a secure connection
to Telegram. To overcome this limitation, the program saves the captured image as a compressed JPEG
file on the memory card before uploading it.

You will also learn how to check available memory and handle potential failures during image capture,
file operations and uploading, making your application more reliable.

**What you will learn**

#. Trigger image capture using a Telegram command.
#. Save camera images as JPEG files on the memory card.
#. Upload images to Telegram using a ``multipart/form-data`` request.
#. Manage limited memory and handle errors throughout the process.

By the end of this lesson you will have a simple remote camera system that can serve as the foundation
for projects such as home monitoring, wildlife observation and IoT applications.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* the camera module supplied with the kit, already fitted to the board (either the OV3660 or the
  GC2145; the sketch handles both)
* a **microSD card** formatted as FAT32
* a 2.4 GHz Wi-Fi network
* a phone with Telegram, and the bot created in lesson 01

**Configuring the sketch**

Open ``08_telegram/05_camera_photos_telegram/05_camera_photos_telegram.ino`` and fill
in the four settings at the top:

* ``WIFI_SSID`` - the name of your 2.4 GHz network
* ``WIFI_PASS`` - its password
* ``BOT_TOKEN`` - the token BotFather gave you in lesson 01
* ``CHAT_ID`` - your own chat id, as read in lesson 02

**Running the project**

#. Insert the microSD card into the Camera Extension Board.
#. Switch the extension board **off**.
#. Upload the sketch to the Nano ESP32.
#. Switch the extension board **on**, then press **RESET**.
#. In Telegram, send ``/photo``.

**Expected result**

After a few seconds the photograph appears in the conversation as a photo. Send ``/status`` to read
the uptime, the number of photos uploaded and the free heap memory.

.. note::

   ``CHAT_ID`` does two things in this sketch: it is the address photographs are sent to, and it is
   the only chat allowed to ask for them. A message from any other chat is logged on the Serial
   Monitor and never answered - which matters here more than anywhere else, because a stranger who
   could ask would be operating your camera.

2. Code
-------

**Image capture and upload workflow**

The program never holds the whole picture in memory at once. Each stage releases what it no longer
needs, so the next stage has room to work:

.. code-block:: text

   check free heap  ->  captureJpeg()  ->  write the JPEG to the card  ->  free the buffer
        ->  read the JPEG file  ->  build the multipart body  ->  POST  ->  free the body  ->  check the reply

**Checking available memory**

Before capturing anything, the program compares the free heap with ``MIN_FREE_HEAP``. If the value is
below the threshold, it reports the problem and returns without taking a picture:

.. code:: cpp

   uint32_t heap = ESP.getFreeHeap();
   if (heap < MIN_FREE_HEAP) {
     bot.sendMessage(chat, "Not enough free memory for a photo right now. Press RESET once.", "");
     return;
   }

``ESP.getFreeHeap()`` reports the total free heap. It is not a guarantee that a block of that size can
be allocated in one piece, because the heap can be fragmented; ``ESP.getMaxAllocHeap()`` reports the
largest single block and is the stricter number. The check is a guard against starting an upload that
cannot finish, not a proof that it will succeed.

**Capturing and saving the image**

The picture is taken with ``ext.camera.captureJpeg()``, which encodes it as a standard JPEG whichever
module is fitted - the OV3660 already outputs JPEG, while the GC2145 outputs raw colour that has to be
encoded first. The buffer it returns is written to the card and then freed:

.. code:: cpp

   size_t jpgLen = 0;
   uint8_t *jpg = ext.camera.captureJpeg(&jpgLen, 85);   // whatever sensor is fitted, JPEG
   if (!jpg) {
     bot.sendMessage(chat, "The camera did not answer. Is the expansion board switched on?", "");
     return;
   }

   bool saved = false;
   FILE *file = ext.sd.open(path, "wb");
   if (file) {
     saved = (fwrite(jpg, 1, jpgLen, file) == jpgLen);
     ext.sd.close(file);
   }
   free(jpg);

Freeing the buffer before the upload matters: it is the JPEG file that is read back for the request,
typically a few tens of kilobytes, while a full camera frame is several hundred.

**Building the multipart request**

A ``multipart/form-data`` body carries more than one part in a single request. The parts are separated
by a **boundary**, a string that is declared in the request header and repeated in the body:

.. code-block:: text

   Content-Type: multipart/form-data; boundary=----nanoesp32

   ------nanoesp32
   Content-Disposition: form-data; name="chat_id"

   123456789
   ------nanoesp32
   Content-Disposition: form-data; name="photo"; filename="photo.jpg"
   Content-Type: image/jpeg

   <the JPEG bytes, unmodified>
   ------nanoesp32--

The boundary has to be a string that cannot occur inside the payload; with binary data, any short
string might appear by accident, which is why the library version uses a long one. The trailing
``--`` marks the end of the body. The sketch builds the same structure in three strings and one
buffer:

.. code:: cpp

   const String boundary = "----nanoesp32";
   String head = "--" + boundary + "\r\n"
                 "Content-Disposition: form-data; name=\"chat_id\"\r\n\r\n" + chat + "\r\n" +
                 "--" + boundary + "\r\n"
                 "Content-Disposition: form-data; name=\"photo\"; filename=\"photo.jpg\"\r\n"
                 "Content-Type: image/jpeg\r\n\r\n";
   String tail = "\r\n--" + boundary + "--\r\n";

   size_t total = head.length() + (size_t)fileSize + tail.length();
   uint8_t *body = (uint8_t *)malloc(total);       // one contiguous block
   if (body == nullptr) {                          // the allocation can fail
     fclose(fp);
     bot.sendMessage(chat, "Not enough free memory for a photo right now.", "");
     return;
   }

   memcpy(body, head.c_str(), head.length());
   size_t got = fread(body + head.length(), 1, fileSize, fp);
   fclose(fp);

   if (got != (size_t)fileSize) {                  // a short read would upload a broken file
     free(body);
     bot.sendMessage(chat, "Could not read the picture completely. Try /photo again.", "");
     return;
   }
   memcpy(body + head.length() + got, tail.c_str(), tail.length());

Every resource opened here is closed again on every path: ``fclose()`` after the read, ``free()``
before each early return. The size of the JPEG is not fixed - a dark frame compresses to a few
kilobytes and a detailed one to several tens - so the buffer is sized from ``ftell()`` at run time and
never assumed.

**Sending the HTTP request**

The body is posted to the Bot API's ``sendPhoto`` endpoint, with ``HTTPClient``:

.. code:: cpp

   String url = String("https://api.telegram.org/bot") + BOT_TOKEN + "/sendPhoto";
   http.begin(client, url);
   http.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);
   http.useHTTP10(true);                            // see the note below
   int status = http.POST(body, total);
   String result = http.getString();

``useHTTP10(true)`` is a workaround for the environment this kit is tested on - Arduino ESP32 core
**2.0.18-arduino.5** with this version of ``HTTPClient``, where a chunked reply is read as an empty
string. It is not a general requirement: HTTP/1.1 is the correct protocol for this request, and other
implementations upload the same way without it. The setting is kept because it makes the reply
readable on this core, and because it is easy to explain; if a later core fixes the reader, it can be
removed.

**Checking the upload result**

The reply is parsed rather than searched, so both the verdict and the reason are available:

.. code:: cpp

   bool ok = false;
   String description;
   if (result.length() > 0) {
     JsonDocument doc;
     if (!deserializeJson(doc, result)) {
       ok = doc["ok"] | false;
       description = String((const char *)(doc["description"] | ""));
     }
   }

   if (status == 200 && ok)                       photosSent++;
   else if (result.length() == 0)                 /* no reply: unconfirmed */
   else if (description.length() > 0)             /* Telegram explains why */
   else                                           /* reply not understood */

Four outcomes are distinguished: a confirmed upload, no reply at all (the result is unknown, not
necessarily a failure), a refusal that carries Telegram's own description, and a reply that could not
be parsed. The first increments the counter; the other three send the corresponding message to the
chat.

.. note::

   **Comparing image upload methods.** In the vision lesson in chapter 7 the JPEG was encoded as
   base64 text inside a JSON request; here it is sent as binary data in a ``multipart/form-data``
   body. Neither method is better in general - each online service defines the format it accepts.
   The chat API takes an image as a URL or as a base64 data URL; the Telegram Bot API takes a photo
   as a file upload or as a public URL. The camera and the board are the same in both cases; only the
   envelope changes, and reading the service's documentation for "how do I attach a file" is what
   decides it.

.. literalinclude:: ../_code/08_telegram/05_camera_photos_telegram/05_camera_photos_telegram.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - send ``/photo`` twice
        - two pictures, and ``TG_0001.JPG`` / ``TG_0002.JPG`` on the card
    *   - send ``/status`` before and after
        - the free heap returns to roughly where it started: each block was freed
    *   - take the card out, then send ``/photo``
        - a message about the card rather than a crash
    *   - cover the lens, then photograph a detailed scene
        - the file size changes by an order of magnitude; the buffer is sized at run time
    *   - change the boundary in the header only
        - Telegram rejects the request, which shows what the boundary is for
    *   - message from a second phone
        - nothing at all, and ``REFUSED`` on the Serial Monitor

**Further exercise.** Add a caption to the photo, sent as a third part of the body named ``caption``.
It is the same pattern: one more ``Content-Disposition`` block, one more part.

4. Troubleshooting
------------------

**"Telegram refused the picture: …"**
 * *Cause:* the text after the colon is Telegram's own description.
 * *Solution:* it names the problem - an unreadable image, a wrong field name, a boundary that does
   not match between header and body.

**"No reply from Telegram, so the upload is unconfirmed."**
 * *Cause:* the request was written but no reply could be read, so the result is unknown.
 * *Solution:* check the chat before retrying - the photo may have arrived.

**"Not enough free memory for a photo right now".**
 * *Cause:* the free heap is below ``MIN_FREE_HEAP``, or the block could not be allocated.
 * *Solution:* press RESET. The number printed before the message shows how far short it is.

**"Could not save the picture - is the card in?"**
 * *Cause:* no card, or one that is not FAT32, so ``ext.sd.begin()`` never mounted it.
 * *Solution:* format the card as FAT32 and reseat it.

**Nothing answers any message.**
 * *Cause:* ``CHAT_ID`` or ``BOT_TOKEN`` is still the placeholder, so the sketch stopped in
   ``setup()``.
 * *Solution:* the Serial Monitor says which one; fill it in and upload again.

5. Summary
----------

* Each stage releases what it no longer needs, so the whole picture is never in memory at once.
* The upload is a ``multipart/form-data`` body: a boundary in the header, the chat id, the JPEG, a
  closing boundary.
* The reply is parsed, and the four possible outcomes are reported separately rather than assumed.
* ``useHTTP10(true)`` is a workaround for the tested core, not a rule of HTTP.

Lesson 06 moves from pictures to conversation: the same bot starts answering questions.
