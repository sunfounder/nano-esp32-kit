.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

03 Ask the Sensors on Telegram
==============================

The goal of this lesson is to ask the board about the room from your phone. You send ``status``, the
board measures the light, and answers in one sentence: a percentage, a word, and the raw value behind
them. Left alone, it sends the same report every five minutes without being asked.

The board has no words of its own - a light sensor produces a number between 0 and 4095, and a number
is useless on a phone held at arm's length. So the sketch translates it: divide it into a percentage,
then decide which of four words that percentage deserves (``bright``, ``comfortable``, ``dim``,
``dark``). That translation is ordinary code, not a model, and it is the part the reader of the
message actually uses.

A report needs two more things besides the words. It must be available **when asked**, which means
measuring again at the moment of the request rather than sending a stale value. And it must be able to
speak **unasked**, on a schedule - which needs a clock. That clock has to start after the Wi-Fi
connection, or the first scheduled report arrives in the same second as the boot and looks like a
fault.

**What you will learn**

#. Turn a raw sensor reading into a sentence a person can act on.
#. Answer a command with a fresh measurement.
#. Send a periodic report, with its clock started at the right moment.

When you finish this lesson you will be able to report a room from anywhere, without opening a web
page.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* a 2.4 GHz Wi-Fi network
* the bot and Chat ID from lesson 02
* a light sensor (phototransistor) and a 5.1 kΩ resistor

**Configuring the sketch**

Open ``08_telegram/03_ask_sensors_telegram/03_ask_sensors_telegram.ino`` and fill in
the four settings at the top:

* ``WIFI_SSID`` - the name of your 2.4 GHz network
* ``WIFI_PASS`` - its password
* ``BOT_TOKEN`` - the token from BotFather
* ``CHAT_ID`` - your Chat ID, as read in lesson 02

**Running the project**

#. Wire the sensor: the **short** leg to ``3V3``, the **long** leg to ``A2`` and through the 5.1 kΩ resistor to ``GND``.
#. Switch the extension board **off**, upload, switch it **on**, then press **RESET**.
#. In Telegram, send ``status``.

**Expected result**

The board answers with a sentence such as ``Light: 18% (dim), raw 742.``, and one report of the same
kind arrives on its own five minutes later. Cover the sensor, send ``status`` again, and the words
change.

.. note::

   The sensor sits on ``A2``, the pin every light project has used since the display chapter.
   ``A0`` and ``A1`` are the panel's data/command and clock lines, and they stay the panel's
   whether or not a sketch initialises it.

2. Code
-------

Open ``08_telegram/03_ask_sensors_telegram/03_ask_sensors_telegram.ino`` and upload it.

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi  ->  send "Board online" together with one reading

   loop      ->  every second:     any message?  ->  status  ->  measure now  ->  answer
             ->  every 5 minutes:  measure       ->  send "Scheduled report", unasked

Two timers run side by side and never block each other, which is why the board can answer at any
moment and still keep its own schedule.

**Turning a reading into a sentence**

The thresholds are not physics; they are a decision, written where you can change it:

.. code:: cpp

   int raw = analogRead(LIGHT_PIN);
   int percent = map(raw, 0, 4095, 0, 100);

   String verdict;
   if (percent > 75)      verdict = "bright";
   else if (percent > 45) verdict = "comfortable";
   else if (percent > 20) verdict = "dim";
   else                   verdict = "dark";

   return String("Light: ") + percent + "% (" + verdict + "), raw " + raw + ".";

The reply is therefore ``Light: 18% (dim), raw 742.`` - two numbers and one word. The percentage is
for a person; the raw value is what you would look at while debugging, when the percentage is
obviously wrong.

**Answering a command**

``status`` does not read a stored value; it takes a fresh reading at the moment the message arrives:

.. code:: cpp

   if (lower == "status" || lower == "/status") {
     bot.sendMessage(from, lightSentence(), "");     // analogRead() runs inside this call
   }

**Scheduling the report**

The report needs a clock, and the clock needs a starting point. ``millis()`` counts from power-on, so
it is already at 30000 when the board finishes booting; a clock that began at zero would fire
immediately:

.. code:: cpp

   static bool clockStarted = false;
   if (!clockStarted) { lastReport = millis(); clockStarted = true; }

   if (millis() - lastReport >= REPORT_MS) {
     lastReport = millis();
     bot.sendMessage(CHAT_ID, "Scheduled report. " + lightSentence(), "");
   }

.. note::

   **"Dim" is a judgement, not a measurement.** Twenty percent is dim in a study and normal in a
   hallway; the sensor has no opinion. Moving the four thresholds is therefore a design change, not a
   calibration - and the reading either side of a threshold will flip the word while the number
   barely moves.

.. literalinclude:: ../_code/08_telegram/03_ask_sensors_telegram/03_ask_sensors_telegram.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - send ``status`` with your hand over the sensor, then without
        - two different sentences from one command, and a different word in each
    *   - send ``status`` twice in a row
        - two fresh readings: the value is measured, not remembered
    *   - wait five minutes
        - a scheduled report arrives with no message from you
    *   - set ``REPORT_MS`` from ``5 minutes`` to ``20 seconds``
        - the phone becomes annoying, which is a design decision and not a bug
    *   - change the four thresholds
        - the words change while the numbers stay where they were
    *   - message from a second phone
        - no reply, and ``REFUSED`` on the Serial Monitor

**Further exercise.** Add a rule of your own: if two scheduled reports in a row are darker than 20
percent, prefix the next message with ``ALERT``. The board then stops reporting and starts watching.

4. Troubleshooting
------------------

**The reading is always 0 or always 4095.**
 * *Cause:* the divider is missing or on the wrong leg, so the pin floats or sits at a rail.
 * *Solution:* the **short** leg to ``3V3``, the **long** leg to ``A2`` and through the 5.1 kΩ
   resistor to ``GND``.

**status gets no answer.**
 * *Cause:* the word is compared exactly; ``status`` and ``/status`` work, ``what is the light`` does
   not.
 * *Solution:* the bot answers unknown words with the command it does understand - read that reply.

**No scheduled reports, although status works.**
 * *Cause:* five minutes have not passed since the board booted.
 * *Solution:* that is the interval. Lower ``REPORT_MS`` to watch it sooner.

**A stranger gets no answer, but the LED scenario in the previous lesson seemed friendlier.**
 * *Cause:* it was. Reply to a stranger and you confirm the device exists; this lesson keeps the
   silence.

5. Summary
----------

* A reading becomes a sentence: a percentage for the person, the raw value for the debugger.
* A command measures again; a scheduled report measures on a clock that starts after Wi-Fi is up.
* The thresholds are a judgement written in the sketch, and changing them changes the words, not the
  sensor.

Lesson 04 gives the bot more than one thing to do: a table of devices, addressed by name.
