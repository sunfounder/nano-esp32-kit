.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _live_gesture_recognition:

05 Live Gesture Recognition
===========================

*You will wave at the sensor and watch the board name the gesture as you make it - and the light
comes on when wave is decided, goes off when another label is decided, and times out after two
seconds without a decision.*

**What is new here.** Every lesson so far worked on files. This one works on the present: a
rolling window of the last three seconds, re-measured four times a second, classified with the
model you saved. A single answer is not enough for a device, though: the same label must win four
times in a row before the sketch believes it. A decided label is then held for the light - every
decided vote refreshes a two-second timer, and a new decided label replaces the held one.

In this lesson, you will build:

* a ring buffer that always holds the last 150 readings once it is full
* a fresh classification every 250 ms, with the winning probability as its confidence
* a vote that needs four identical answers in a row, and a two-second hold that covers a vote that
  stalls; a new decided label replaces the held one

1. Setup
--------

**What You Need**

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32 + Nano ESP32 Camera Extension Board
        - \-
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_phototransistor`
        - \-
    *   - the microSD card with ``model.csv`` from the lesson that trained the classifier
        - \-

The resistor is **5.1 kΩ**. The light is the **on-board LED**; no extra LED is added. The panel and
the camera are on the expansion board but are not used in this lesson.

**Software Requirements**

Nothing to install: the sketch uses no library beyond the board package, and the card is mounted
by the ``card_setup.h`` that ships in the sketch folder. The board package and pin-numbering
setting are on :doc:`/get_start/first_run`.

**Wiring**

The light sensor is the same circuit from the start of the chapter: keep it on ``A2``. The LED is
already on the board.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - phototransistor, **short** leg
        - the collector
    *   - phototransistor, **long** leg
        - ``A2`` **and** the 5.1 kΩ resistor
        - the emitter; all three in the same row
    *   - other leg of the resistor
        - a ``GND`` socket
        - turns the light-driven current into a voltage

.. image:: /img/wiring/wiring_phototransistor.png
    :width: 100%
    :align: center
    :alt: Phototransistor on A2 with its 5.1 kohm resistor to GND, on the breadboard beside the expansion board

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``06_edge_ai/05_live_gesture_recognition/05_live_gesture_recognition.ino`` in the code you
   downloaded.
#. Insert the card with ``model.csv``, **label up**.
#. Leave the light sensor on ``A2``. Switch the expansion board **off**, upload, switch it **on**
   again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Wait for the ``labels:`` and ``watching ...`` lines, give the window three seconds to fill, then
   wave at the sensor, cover it, and hold still. Watch the ``decided:`` lines and the on-board LED.

**Expected result**

.. code-block:: text

   Live Gesture Recognition
   card mounted at 400 kHz
   labels: still wave cover
   watching 3000 ms, voting 4 times in a row
   decided: wave     (86%)  mean 2365  swing 1246
   decided: cover    (87%)  mean  980  swing   40
   decided: still    (79%)  mean 2400  swing   45

The first two lines come from ``setup()``; the ``labels:`` line names every label in the model, and
the ``watching`` line states the window and the vote target. A ``decided:`` line is printed only when
the decided label changes. The percentages and feature values belong to your recordings, so they
will differ; the order of the lines is the order in which you make the gestures.

The LED follows the held label: a decided ``wave`` turns it on, a decided ``still`` or ``cover``
turns it off. If the vote stalls and no label is decided, the two-second hold ends and the LED goes
off.

.. literalinclude:: ../_code/06_edge_ai/05_live_gesture_recognition/05_live_gesture_recognition.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           LED output low,
                           card mount -> failed: "card not mounted..." and stop,
                           loadModel() -> no file: "no model.csv", stop,
                           compute w1, w2 and bias for each label,
                           print "labels: ..." and "watching ... ms, voting ... times"
   loop      ->  every 20 ms: read A2 into the ring, advance the index,
                                count the filled samples up to 150
              ->  every 250 ms: features of the filled window, forward and softmax,
                                vote: same label -> count up to 4, else reset to 1,
                                decided if count >= 4:
                                  heldAt = millis(),
                                  if the label changed: print "decided: ..." and update it
                                holdActive = held label exists and < 2000 ms old,
                                lightOn = holdActive and the label is "wave",
                                write the on-board LED

**The window is a ring.** One write per sample; the index wraps, so the array never grows:

.. code-block:: cpp

   window[windowIndex] = (uint16_t)analogRead(LIGHT_PIN);
   windowIndex = (windowIndex + 1) % WINDOW;
   if (windowFilled < WINDOW) windowFilled++;

Until ``windowFilled`` reaches 150, the features are computed from the samples so far. The first
three seconds after RESET are a filling period, so give the window time to fill before trusting
the answer. Once it is full, the array always holds the most recent three seconds; the mean and
swing do not care about the order inside the ring.

**Sampling and classifying have separate clocks.** A sample is due every 20 ms; a classification
every 250 ms. The two tests are independent, so a sample never waits for a classification:

.. code-block:: cpp

   if (millis() - lastSample >= SAMPLE_MS) {
     lastSample = millis();
     window[windowIndex] = (uint16_t)analogRead(LIGHT_PIN);
     windowIndex = (windowIndex + 1) % WINDOW;
     if (windowFilled < WINDOW) windowFilled++;
   }

The classification block has the same shape: when ``millis() - lastClassify >= STEP_MS``, it stamps
``lastClassify`` and then computes the features, the forward pass, the vote and the hold.

**Confidence is the winning probability.** The forward pass from the previous lesson normalises the
three probabilities; the largest one is printed as the confidence:

.. code-block:: cpp

   for (uint8_t g = 0; g < groupCount; g++) {
     probability[g] /= total;
     if (probability[g] > probability[best]) best = g;
   }
   *confidence = probability[best];

**The vote turns a prediction into a decision.** One answer means little; the vote is a small
counter that resets the moment the answer changes:

.. code-block:: cpp

   if (guess == voteLabel) {
     if (voteCount < VOTE_TARGET) voteCount++;
   } else {
     voteLabel = guess;
     voteCount = 1;
   }
   bool decided = (voteCount >= VOTE_TARGET);

**The hold is a timeout, not a minimum on-time.** Every decided vote refreshes ``heldAt``. A new
decided label replaces the held one immediately; if no label is decided for two seconds, the hold
ends. That is what makes a stalled vote go dark instead of leaving the light on forever:

.. code-block:: cpp

   if (decided) {
     heldAt = millis();
     if (guess != heldLabel) {
       heldLabel = guess;
       Serial.printf("decided: %-8s (%.0f%%)  mean %4.0f  swing %4.0f\n",
                     groups[guess].label, confidence * 100.0f, mean, swing);
     }
   }

.. code-block:: cpp

   bool holdActive = (heldLabel >= 0) && (millis() - heldAt < HOLD_MS);
   bool lightOn = holdActive && (strcmp(groups[heldLabel].label, "wave") == 0);
   digitalWrite(LED_PIN, lightOn ? HIGH : LOW);

.. figure:: img/live_gesture.png
   :width: 100%
   :align: center
   :alt: The live gesture flow: sample every 20 ms, ring buffer of 150 readings, classify every 250 ms, vote four times, hold for 2000 ms, light the LED

   Illustrative: the live loop and the two filters, the vote and the hold.

.. note::

   **Going deeper — only if you are curious.** Sampling and classifying run on different clocks on
   purpose: classifying every sample would waste time and produce a flickering answer, and
   sampling less often than the recordings did would make live features incomparable with the
   training ones. The window length has to match the recordings exactly for the same reason. The
   vote and the hold are the two cheapest filters there are, and almost every real gesture device
   has them: raise ``VOTE_TARGET`` and the light becomes harder to trigger but almost never
   flickers; lower it and it reacts faster but stutters. A new decided label replaces the held one;
   the hold only covers a vote that stalls.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change and watch the LED and the ``decided:``
lines:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - wave once, then stop
        - the LED comes on after wave wins four votes in a row; when still wins four votes it goes
          off. The three-second window adds lag; the two-second hold is not a minimum on-time
    *   - ``VOTE_TARGET`` ``4`` → ``1``
        - the light flickers with the raw classifier: one answer is no longer debounced
    *   - ``VOTE_TARGET`` ``4`` → ``12``
        - you have to hold the gesture for three seconds before a decision
    *   - ``HOLD_MS`` ``2000`` → ``200``, then wave and hover a hand halfway so no label wins four
          votes
        - the LED stays on after the wave decision and goes dark after 0.2 s instead of 2 s; the
          hold is the timeout for a stalled vote
    *   - change the light condition from ``"wave"`` to ``"cover"``
        - cover the sensor and the LED comes on: the label is just a string
    *   - ``WINDOW`` ``150`` → ``50``
        - the answer reacts faster but is much less stable, and the live features no longer match
          the three-second recordings

**Try it yourself.** No upload needed. Wave once, then stop. Count the ``decided:`` lines and note
whether the LED goes off because a new ``still`` was decided or because the two-second hold ran
out. The sketch prints a decided line only when the label changes, so a silent light is not the
same as a light that timed out.

**Further exercise.** Make a second gesture turn the light off early - cover the sensor during the
hold. It is one more branch on the same ``heldLabel``, and it is how a device supports "cancel".

4. Troubleshooting
------------------

**no model.csv**

* **Cause:** ``model.csv`` is missing from the root of the card.
* **Solution:** run the lesson that trained the classifier once, then come back. The sketch waits
  after this line, so press RESET after the file is on the card.

**The sketch stops after card mounted at 400 kHz and prints no labels: line**

* **Cause:** ``model.csv`` exists but its rows cannot be parsed, so ``loadModel()`` returns false.
* **Solution:** compare the file with the six-column example from the classifier lesson; delete it
  and retrain if it is damaged.

**Nothing is ever decided.**

* **Cause:** the answers keep changing, so the vote never reaches four; or the sensor is not
  changing at all.
* **Solution:** lower ``VOTE_TARGET`` to 1 to see the raw answers and their ``mean``/``swing``; if
  both are frozen, check the wiring. Otherwise record more consistent takes.

**The light turns on when nothing is happening.**

* **Cause:** a bright window behind you is moving, or a label's centre covers "still".
* **Solution:** check the ``mean`` and ``swing`` printed on the deciding line; aim the sensor away
  from the window and record more still takes.

**The light stays on.**

* **Cause:** the last decided label is still ``wave`` and the input keeps voting for it, or the
  vote has stalled less than two seconds ago.
* **Solution:** watch the decided lines and the labels. A constant wave keeps it on; if the vote
  stalls, the hold ends after ``HOLD_MS``.

**The light goes off sooner than two seconds after I stop waving.**

* **Cause:** four ``still`` answers decided a new label, which replaced the held wave. The hold is
  a timeout, not a minimum on-time.
* **Solution:** read the decided lines. If you want to see the hold, hover a hand halfway so no
  label gets four votes, and watch the light time out.

**swing is near zero while your hand moves**

* **Cause:** the hand is outside the sensor's range.
* **Solution:** move within about 10 cm of the sensor.

5. Summary
----------

You have built a device that watches, decides and acts:

* a ring buffer gives you the last three seconds once it is full; sampling and window length match
  the recordings
* the confidence is the winning probability, printed with each decision
* a vote needs four identical answers in a row; a new decided label replaces the held one
* a two-second hold covers a vote that stalls; it is a timeout, not a minimum on-time

That is the hand-built part of Edge AI: no cloud, no account, every number accounted for. Next the
chapter switches to Edge Impulse Studio and the camera: fifty pictures of three things, and a model
trained in the browser.
