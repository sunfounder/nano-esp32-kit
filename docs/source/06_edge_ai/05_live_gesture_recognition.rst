.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
05 Live Gesture Recognition
===========================

*You will wave at the sensor and watch the board name the gesture as you make it - and the light
comes on and stays on, because the sketch waits for four agreeing answers before it believes any of
them.*

**What is new here.** Every lesson so far worked on files. This one works on the present: a
rolling window of the last three seconds, re-measured four times a second, classified with the
model you saved. A single answer is not enough for a device, though: the same label must win four
times in a row before the sketch believes it, and the light stays on for two seconds after the last
decided vote.

In this lesson, you will build:

* a ring buffer that always holds the last 150 readings
* a fresh classification every 250 ms, with the winning probability as its confidence
* a vote that needs four identical answers in a row, and a hold that keeps the light on for two
  seconds after the last vote

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the card with ``model.csv`` from the lesson that trained the classifier
* the light sensor still on ``A2``
* the on-board LED - built in, no extra part

**Three steps to see it**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Wait for the ``labels:`` line - it names the gestures it knows - and the ``watching ...`` line.
#. Wave a hand, then cover the sensor, then hold still.

You should see a ``decided:`` line each time the decided label changes. A wave line looks like
``decided: wave (88%)  mean 1300  swing 800``; the light comes on and stays on for ``HOLD_MS``
after the last decided wave. Cover the sensor and the next decided label is ``cover``, which turns
the light off.

2. Code
-------

Open the sketch of this lesson,
``06_edge_ai/05_live_gesture_recognition/05_live_gesture_recognition.ino``, and upload it.

**One thing to notice.** The window is a ring: one write per sample, and it never grows. After
three seconds it always contains the most recent 150 readings, which is exactly the window the
recordings used:

.. code:: cpp

   window[windowIndex] = (uint16_t)analogRead(LIGHT_PIN);
   windowIndex = (windowIndex + 1) % WINDOW;
   if (windowFilled < WINDOW) windowFilled++;

**Confidence is the winning probability.** The previous lesson turned the sums into three
percentages; the sketch prints the largest of them as the confidence. The code normalises the
probabilities and keeps the best one:

.. code:: cpp

   for (uint8_t g = 0; g < groupCount; g++) {
     probability[g] /= total;
     if (probability[g] > probability[best]) best = g;
   }
   *confidence = probability[best];

**The vote is what turns a prediction into a decision.** One right answer means little; the vote
is a small counter that resets the moment the answer changes:

.. code:: cpp

   if (guess == voteLabel) {
     if (voteCount < VOTE_TARGET) voteCount++;
   } else {
     voteLabel = guess;
     voteCount = 1;
   }
   bool decided = (voteCount >= VOTE_TARGET);

**Every decided vote refreshes the hold.** The light is on while the last decided label is
``wave`` and the last decided vote is less than ``HOLD_MS`` old:

.. code:: cpp

   if (decided) {
     heldAt = millis();                 // every decided vote refreshes the hold
     if (guess != heldLabel) {
       heldLabel = guess;
       Serial.printf("decided: %-8s (%.0f%%)  mean %4.0f  swing %4.0f\n",
                     groups[guess].label, confidence * 100.0f, mean, swing);
     }
   }

.. code:: cpp

   bool holdActive = (heldLabel >= 0) && (millis() - heldAt < HOLD_MS);
   bool lightOn = holdActive && (strcmp(groups[heldLabel].label, "wave") == 0);
   digitalWrite(LED_PIN, lightOn ? HIGH : LOW);

.. note::

   **Going deeper — only if you are curious.** Sampling and classifying run on different clocks
   on purpose: samples every 20 ms, classification every 250 ms. Classifying on every sample would
   waste time and produce a flickering answer, and sampling less often than the recordings did
   would make live features incomparable with the training ones. The window length has to match
   the recordings exactly for the same reason. The vote and the hold are the two cheapest filters
   there are, and almost every real gesture device has them in some form: raise ``VOTE_TARGET``
   and the light becomes harder to trigger but almost never flickers; lower it and it reacts
   faster but stutters. There is no correct value - there is a value that suits how you use the
   device.

.. literalinclude:: ../_code/06_edge_ai/05_live_gesture_recognition/05_live_gesture_recognition.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - wave once, then stop
        - the light comes on after wave wins four votes in a row and stays on for ``HOLD_MS``
          after the last decided wave; the three second window adds its own lag
    *   - ``VOTE_TARGET`` ``4`` → ``1``
        - the light flickers with the classifier - a raw prediction used directly
    *   - ``VOTE_TARGET`` ``4`` → ``12``
        - you have to wave for three seconds before anything happens
    *   - ``HOLD_MS`` ``2000`` → ``200``
        - the light is on only while the wave decisions continue
    *   - change the decision to ``cover`` instead of ``wave``
        - cover the sensor and the light comes on: the label is just a string
    *   - ``WINDOW`` ``150`` → ``50``
        - the answer reacts faster but is much less stable: a shorter memory

**Then try a challenge.** Make a second gesture turn the light off early - cover the sensor during
the hold. It is one more branch on the same ``heldLabel``, and it is how a device supports "cancel".

4. Troubleshooting
------------------

**no model.csv.**
 * *Cause:* ``model.csv`` is missing, or the card was reformatted.
 * *Solution:* run the classifier lesson once, then come back.

**Nothing ever decides.**
 * *Cause:* the answers keep changing, so the vote never reaches four; or the sensor is not
   changing at all.
 * *Solution:* lower ``VOTE_TARGET`` to 1 to see the raw answers and their ``mean``/``swing``; if
   both are frozen, check the wiring. Otherwise record more consistent takes.

**The light turns on when nothing is happening.**
 * *Cause:* a bright window behind you is moving, or a label's centre covers "still".
 * *Solution:* check the ``mean`` and ``swing`` printed on the deciding line; aim the sensor away
   from the window and record more still takes.

**The light stays on.**
 * *Cause:* the last decided label is still ``wave`` and the input keeps voting for it, or
   ``HOLD_MS`` is long.
 * *Solution:* watch the decided lines and the labels; the hold refreshes on every decided vote,
   so a constant input keeps it on.

**swing is near zero while your hand moves.**
 * *Cause:* the hand is outside the sensor's range.
 * *Solution:* move within about 10 cm of the sensor.

5. Summary
----------

You have built a device that watches, decides and acts:

* a ring buffer gives you the last three seconds without growing; sampling and window length match
  the recordings
* the confidence is the winning probability from the scores lesson, printed with each decision
* a vote needs four identical answers in a row; a hold keeps the light on for two seconds after the
  last decided vote
* the live loop, the vote and the hold are now one sketch

That is the hand-built part of Edge AI: no cloud, no account, every number accounted for. Next the
chapter switches to Edge Impulse Studio and the camera: fifty pictures of three things, and a model
trained in the browser.
