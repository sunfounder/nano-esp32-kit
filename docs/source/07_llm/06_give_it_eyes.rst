.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

06 Give It Eyes
===============

The goal of this lesson is to **let the board look at something**. Point the camera at yourself, press
BOOT, and the on-board LED comes on for three seconds if the model says there is a person in the picture.

A sensor gives you one number. A camera plus a vision model gives you a description - "a hand", "an empty
wall", "a person at a desk" - and that description becomes the input to a decision. The lesson has three
steps, and each one has its own constraint: **keep the picture** before anything else can fail, **send
it** in the form the API accepts, and **decide** what the sentence means.

That last step is where the honesty belongs. The decision in this sketch is a keyword search, and it is
deliberately fragile; the experiment at the end shows exactly how, and how to make it solid.

**What you will learn**

#. Capture a frame and keep it as a JPEG before asking anything.
#. Attach an image to a request, as base64 text inside the message.
#. Turn a written answer into a yes or no, and see where that breaks.
#. Keep the photograph when the request fails.

By the end of this lesson you will have a device that reacts to what it sees, and a clear idea of which
part of it can be trusted.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* the camera module supplied with the kit, already fitted
* a microSD card formatted as FAT32
* a 2.4 GHz Wi-Fi network
* an API key for a model that can see pictures

**Configuring the sketch**

Open ``07_llm/06_give_it_eyes/06_give_it_eyes.ino`` and check the settings:

* ``WIFI_SSID``, ``WIFI_PASS`` - your network
* ``AI_KEY``, ``AI_MODEL``, ``AI_PATH`` - the three lines from lesson 01
* ``VISION_KEY``, ``VISION_MODEL``, ``VISION_PATH`` - **optional**, for a provider whose picture model is
  different from its text model. Leave them commented out and the ``AI_`` lines are used for both.
* ``SHUTTER_PIN`` - ``15``, the BOOT button
* ``HOLD_MS`` - ``3000``, how long the LED stays on

.. note::

   A text-only model cannot answer this request. If the reply reports an error instead of a description,
   the model name in ``VISION_MODEL`` (or ``AI_MODEL``) is the first thing to check.

**Running the project**

#. Insert the card, switch the expansion board **off**, upload, switch it **on**, press **RESET**.
#. Open the **Serial Monitor** at **115200**.
#. Wait for ``point the camera at something and press BOOT``, then press **BOOT** with your hand in view.

**Expected result**

The picture is saved first, then the exchange is printed:

.. code-block:: text

   vision model: gpt-4o-mini
   point the camera at something and press BOOT

   --- sent to the model -------------------------------
   image : /sdcard/AI_0001.JPG (8213 bytes, base64 inside the request)
   asking: is there a person or a hand in this picture?
   --- model -> board ----------------------------------
   ai:  Yes, there is a hand close to the camera.
   --- board -------------------------------------------
   keyword says yes? yes -> light on for 3 s

The LED lights for three seconds. The photograph stays on the card.

2. Code
-------

**Program flow**

.. code-block:: text

   power on  ->  mount the card, start the camera, join Wi-Fi
   loop      ->  BOOT pressed?
                   grab a frame
                   save it to the card as a JPEG
                   read the file back into memory
                   POST it as base64 inside the message
                   turn the answer into yes or no
                   light the LED for HOLD_MS if yes
                   wait for the button release

**Keep the picture first**

The frame is written to the card before the request is made, and it is the **file** that is uploaded:

.. code:: cpp

   size_t jpgLen = 0;
   uint8_t *jpg = ext.camera.captureJpeg(&jpgLen, 85);
   if (!jpg) { Serial.println("no frame"); return; }

   bool saved = false;
   FILE *file = ext.sd.open(path, "wb");
   if (file) {
     saved = (fwrite(jpg, 1, jpgLen, file) == jpgLen);
     ext.sd.close(file);
   }
   free(jpg);

``captureJpeg`` takes one frame, encodes it as JPEG and hands the sketch a buffer to write and free; the
file on the card is what gets uploaded. Freeing the buffer before the request matters, and saving first
means a failed request costs you nothing but a retry.

**Send it as text, because the API takes text**

The chat API accepts an image as a URL or as a base64 **data URL**; it does not accept raw bytes. So the
JPEG is encoded and embedded in the message:

.. code:: cpp

   AiAnswer answer = aiAskImage("Is there a person or a hand in this picture? "
                                "Answer with yes or no, then one short sentence.",
                                jpeg, jpegLength);

``aiAskImage()`` builds the two-part message - one text part, one ``image_url`` part - and ``aiReadFile()``
has already put the file into memory. The question asks for a yes or no; whether you get one is another
matter.

**Decide with a keyword**

The answer is a sentence, and the sketch reduces it to a boolean:

.. code:: cpp

   bool answerMeansYes(const String &answer) {
     String lower = answer;
     lower.toLowerCase();
     return lower.indexOf("yes") >= 0 || lower.indexOf("person") >= 0;
   }

It is readable, and it is wrong in a specific way: "no person here" contains "person", so the LED lights
at an empty wall. The experiment shows it, and the fix - constrain the answer to one word, then compare
that word - is the same lesson as asking for a number instead of a description.

.. note::

   **The keyword list is the weak point, not the model.** Everything above the call is plumbing: capture,
   encode, post, parse. The one line that decides what the device *does* is this function, and it is
   ordinary code that can be reviewed, tested and fixed.

.. literalinclude:: ../_code/07_llm/06_give_it_eyes/06_give_it_eyes.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - point the camera at your face
        - the answer describes a person and the LED lights
    *   - point it at an empty wall
        - the answer says no - and the LED may still light, because of the keyword search
    *   - make ``answerMeansYes`` look for ``"no"``
        - the light now means the opposite: the decision is yours, not the model's
    *   - put a text-only model in ``AI_MODEL``
        - an error rather than a description: no eyes, no answer
    *   - set ``HOLD_MS`` to ``0``
        - the flash is too short to see; the hold is what makes it visible
    *   - take the card out and press BOOT
        - ``could not save the picture``, and no request is made

**Try it yourself: ask for one word**

Change the question to *"Answer with one word: yes or no."* and replace the keyword search with a
comparison against that word:

.. code:: cpp

   String t = answer.text;
   t.trim();
   t.toLowerCase();
   bool yes = t.startsWith("yes");

Press BOOT against your face, then against the wall. The empty wall no longer lights the LED. You have not
changed the model; you changed the question, and made the answer checkable.

**Further exercise.** Save the answer next to the picture - ``/sdcard/AI_0001.TXT`` with the sentence in
it - so the card holds both what the camera saw and what the model made of it.

4. Troubleshooting
------------------

**camera did not start**
 * *Cause:* the camera is not detected. The expansion board switch, or a loose ribbon cable.
 * *Solution:* switch the board off and on, reseat the ribbon, then RESET.

**could not save the picture**
 * *Cause:* the card is missing, or not FAT32, so ``ext.sd.begin()`` never mounted it.
 * *Solution:* format the card as FAT32 and reseat it - the camera works without it, the save does not.

**no frame**
 * *Cause:* the grab failed; the camera is initialised but busy or under-powered.
 * *Solution:* press BOOT again. Repeated failures point at the power supply.

**problem: … (HTTP 401)**
 * *Cause:* the key does not belong to the endpoint in ``VISION_PATH`` (or ``AI_PATH``).
 * *Solution:* key, model and path from the same provider.

**The answer arrives, but the LED never lights**
 * *Cause:* the sentence contains none of the keywords, for example "I do not see anyone".
 * *Solution:* print the answer, then use the one-word question from the experiment.

5. Summary
----------

* Keep the picture before asking: a failed request then costs nothing.
* A chat API takes images as base64 text, not as bytes.
* The model supplies a sentence; a function in your sketch turns it into a decision.
* A keyword search is the weak link, and asking for one word makes it solid.

Lesson 07 uses everything at once: tools, a loop, the camera and a memory, in one device you could leave
on a shelf.
