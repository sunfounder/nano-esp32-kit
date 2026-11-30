.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

02 Understanding Sensor Data with AI
====================================

In the previous lesson you interacted with a language model by typing questions in the Serial Monitor.
What if the board could collect its own data and ask the question itself?

In this lesson you will connect a light sensor to the Nano ESP32 and let a model interpret its readings.
Every twenty seconds the board measures the light, writes the reading into a prompt, sends it to the
model, and prints the generated answer.

Unlike a person looking at the room, the model has **no direct access** to the sensor or to its
surroundings. It can only use what the prompt tells it - which is why the prompt has to carry the
sensor type, the range, the direction of the scale, and what is being asked. Getting that context right
is the real subject of this lesson.

Cover the sensor, or shine a torch on it, and watch how the answer follows the reading.

**What you will learn**

#. Read analog data from a light sensor.
#. Build a dynamic prompt from a live sensor reading.
#. Provide enough context for a language model to interpret a raw number.
#. Send API requests automatically at regular intervals.
#. Observe how a changing reading changes the answer.

By the end of this lesson you will be able to combine real-world sensor data with a language model,
which is the foundation of the monitoring projects later in this book.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* a 2.4 GHz Wi-Fi network
* the API key used in lesson 01
* a light sensor and a 10 kΩ resistor

**Wiring the sensor**

One leg of the sensor goes to ``3V3``. The other leg goes to ``A0``, and from that same leg a 10 kΩ
resistor goes to ``GND``. The pair forms a voltage divider: more light lowers the sensor's resistance,
which raises the voltage on ``A0``, which raises the reading.

.. note::

   ``A0`` is used here because this chapter uses no display. The TFT panel, if it is plugged into the
   expansion board, is wired to the header pins labelled ``A0`` and ``A1`` - as a **digital** DC and
   clock line - and it holds them whether or not a sketch initialises the display. If your panel is
   attached, move the sensor to ``A4`` and change ``LIGHT_PIN`` to ``A4``; ``A0`` will not read a
   sensor while the panel is connected.

**Configuring the sketch**

Open ``nanoesp32code/07_llm/02_understanding_sensor_data_with_ai/02_understanding_sensor_data_with_ai.ino`` and check the settings:

* ``WIFI_SSID``, ``WIFI_PASS`` - your network
* ``AI_KEY``, ``AI_MODEL``, ``AI_PATH`` - the same three lines as lesson 01
* ``LIGHT_PIN`` - ``A0``, or ``A4`` if the TFT panel is attached
* ``INTERVAL_MS`` - ``20000``, one request every twenty seconds

.. warning::

   This sketch sends an API request every twenty seconds for as long as it has power: three a minute,
   a hundred and eighty an hour, about four thousand a day. Depending on the provider those requests
   may consume credits. Stop the program when you are not using it, or raise ``INTERVAL_MS``. Keep the
   key private as well - anyone who holds it can spend your credit.

**Running the project**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Open the **Serial Monitor** and set the baud rate to **115200**.
#. Wait for the board to join the network. The first question is asked about twenty seconds after
   startup, because that is when the first interval has passed.
#. Read the first answer, then cover the sensor and wait for the next one. Shine a torch on it and wait
   again.

**Expected result**

Each round prints what was sent and what came back:

.. code-block:: text

   --- sent to the model -------------------------------
   reading: 742 out of 4095 (18% of the ADC range), sent with the question
   --- model -> board ----------------------------------
   answer: The light around the sensor is fairly dim, so a lamp nearby would help.
           (96 tokens, 1712 ms)

The reading is not an exact physical measurement, and the answer is not a verdict; a different model,
or the same model twice, may word it differently.

2. Code
-------

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi
   loop      ->  has twenty seconds passed?
                    no  -> return, and let the loop run again in 200 ms
                    yes -> read the light
                        -> write the reading, with its context, into a question
                        -> send the request and wait for the answer
                        -> print what was sent and what came back

**Reading the sensor**

``analogRead()`` returns a number between 0 and 4095 on this board - a 12-bit converter - and that
number is all the sensor gives:

.. code:: cpp

   int raw = analogRead(LIGHT_PIN);
   int percent = map(raw, 0, 4095, 0, 100);

``percent`` is the reading as a fraction of the **converter's range**, not a fraction of the light in
the room. The sensor's resistance does not change linearly with light, so 18% does not mean "18% as
bright as the sun". It is a relative indicator, useful for comparing two readings and not for reporting
lux.

**Building the prompt**

The number becomes a question only when the context travels with it:

.. code:: cpp

   String prompt = String("A photoresistor on a Nano ESP32 measures light as an ADC reading of ") + raw +
                   " on a scale of 0 to 4095, where a higher value means more light. It is a relative "
                   "reading, not a calibrated value in lux. In one short sentence, say how bright it "
                   "is around the sensor and whether someone nearby might want a light on.";

Four pieces of context are in there, and each one changes the answer:

* **what the sensor is** - a photoresistor, not a camera, not a thermometer;
* **the range** - 0 to 4095, so the model can judge whether 742 is near an end;
* **the direction** - higher means brighter, which is not obvious and is not universal;
* **the task** - one sentence, about the light near the sensor, with a decision attached.

Without them the model has a number and no idea what it describes. The next section turns that into an
experiment.

**Scheduling the request**

``delay(20000)`` would stop the board for twenty seconds. A ``millis()`` comparison returns instead, so
the loop keeps running and the sketch stays responsive between requests:

.. code:: cpp

   static uint32_t lastAsk = 0;
   if (millis() - lastAsk < INTERVAL_MS) { delay(200); return; }
   lastAsk = millis();

That removes the long idle delay, but it does not make the request asynchronous: ``aiAsk()`` blocks
while the TLS connection is opened and the answer arrives, which takes one or two seconds. The board is
free between requests, not during them. Making the request itself non-blocking needs a second task or
an asynchronous client, and that is beyond this lesson.

.. note::

   **The percentage is a range fraction.** ``map(raw, 0, 4095, 0, 100)`` divides the converter's scale
   into a hundred steps. Two readings can be compared with it, and a threshold can be written with it -
   but it is not a light measurement, and it cannot be converted to lux without calibrating this
   particular sensor in this particular circuit.

.. literalinclude:: ../_code/07_llm/02_understanding_sensor_data_with_ai/02_understanding_sensor_data_with_ai.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - cover the sensor completely
        - the reading falls, and the answer describes a darker place around the sensor
    *   - shine a torch on it
        - the reading rises, and the answer changes direction
    *   - take the sensor off ``A0``
        - the reading floats and the answer becomes nonsense: it believes the number it is given
    *   - remove the range from the prompt, keep only the number
        - the answer turns vague, because 742 on an unknown scale means nothing
    *   - ``INTERVAL_MS`` from ``20000`` to ``5000``
        - four times as many requests, and four times the cost

**Try it yourself: the same reading, three questions**

Send the same reading with three different tasks. The sensor does not change; only the sentence at the
end of the prompt does.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - *Describe the current light level.*
        - a description, no recommendation
    *   - *Is the current light level suitable for reading a book?*
        - a judgement - and a reminder that an uncalibrated sensor cannot really answer it
    *   - *Suggest ways to improve the lighting conditions.*
        - advice, which may be more general than the reading deserves

**Think about it.** Which of the three could this sensor actually support, and which one asks for a
measurement it cannot make? The model will answer all three confidently, which is exactly why the
limits have to come from you.

**Further exercise.** Send a request only when the reading has changed by more than 200 since the last
one, instead of on a fixed interval. That is how a real monitoring device saves power and credit.

4. Troubleshooting
------------------

**``problem: … (HTTP 401)``**
 * *Cause:* the key does not belong to that endpoint.
 * *Solution:* key, model and path from the same provider.

**``empty reply (HTTP 200, content-length -1)``**
 * *Cause:* a chunked body this core cannot read.
 * *Solution:* ``http.useHTTP10(true)``, which ``ai_client.h`` already sets.

**The answer never changes, whatever the light.**
 * *Cause:* the reading is not in the prompt, or the prompt is a constant.
 * *Solution:* look at the ``reading:`` line printed above each answer; if it moves and the answer does
   not, print ``prompt`` and read what the model actually received.

**The reading stays at 0, or jumps between 0 and 4095.**
 * *Cause:* the divider is missing or on the wrong leg, so the pin floats.
 * *Solution:* one leg to ``3V3``, the other to ``A0`` and through 10 kΩ to ``GND``. If the TFT panel is
   attached, ``A0`` is held by the display - use ``A4``.

**Nothing appears for twenty seconds after RESET.**
 * *Cause:* that is the interval. The first request is sent once ``INTERVAL_MS`` has passed.
 * *Solution:* wait, or lower ``INTERVAL_MS`` while testing.

5. Summary
----------

* The model has no access to the room; it only sees what the prompt contains.
* A reading needs its sensor, range, direction and task around it before it becomes a question.
* The percentage is a fraction of the ADC range, not a measurement of light.
* ``millis()`` removes the long delay; the request itself still blocks for a second or two.
* Sending on a schedule costs money, which is why the interval and the key both matter.

A rule with one threshold could classify brightness too. A model earns its place when the answer has to
be a sentence, and when the same sensor has to answer different questions without a new rule for each
one.

Lesson 03 gives the model something to do with the answer.
