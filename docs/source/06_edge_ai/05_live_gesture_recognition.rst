.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
05 Live Gesture Recognition
===========================

*You will wave at the sensor and watch the board name the gesture as you make it, with a
percentage that says how sure it is.*

**What is new here.** Every lesson so far worked on files. This one works on the present: a
rolling window of the last three seconds, re-measured four times a second, classified with the
model you saved.

In this lesson, you will build:

* a ring buffer that always holds the last 150 readings
* a fresh classification every 250 ms, with a confidence percentage
* an on-board light that shows "I am sure" without any screen

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the card with ``model.csv`` from the previous lesson
* the light sensor still on ``A0``

**Three steps to see it**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Wait for ``model loaded`` - the sketch prints the labels it knows.
#. Wave a hand, then cover the sensor, then hold still.

You should get a new line four times a second, and the on-board light should come on when the
answer is confident.

2. Code
-------

Open the sketch of this lesson,
``nanoesp32code/06_edge_ai/05_live_gesture_recognition/05_live_gesture_recognition.ino``, and
upload it.

**One thing to notice.** The window is a ring: one write per sample, and it never grows. After
three seconds it always contains the most recent 150 readings, which is exactly the window the
recordings used:

.. code:: cpp

   window[windowIndex] = (uint16_t)analogRead(LIGHT_PIN);
   windowIndex = (windowIndex + 1) % WINDOW;
   if (windowFilled < WINDOW) windowFilled++;

**Confidence is a distance, expressed as a ratio.** It says how much closer the winner was
than the runner up - not how "big" the answer is:

.. code:: cpp

   *confidence = (secondD - bestD) / secondD;

.. note::

   **Going deeper — only if you are curious.** Sampling and classifying run on different
   clocks on purpose: samples every 20 ms, classification every 250 ms. Classifying on every
   sample would waste time and produce a flickering answer, and sampling less often than the
   recordings did would make live features incomparable with the training ones. The window
   length has to match the recordings exactly for the same reason.

.. literalinclude:: ../_code/06_edge_ai/05_live_gesture_recognition/05_live_gesture_recognition.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - wave, then stop, then wave again
        - the answer follows within about a second - that is the window filling up
    *   - hold a hand halfway to the sensor
        - confidence drops: this is what "not sure" looks like
    *   - ``STEP_MS`` ``250`` → ``50``
        - five answers a second, and the label flickers between two candidates
    *   - ``WINDOW`` ``150`` → ``50``
        - the answer reacts faster but is much less stable: a shorter memory

**Then try a challenge.** Print the confidence as a bar of ``#`` characters, so the strength of
the answer is visible without reading numbers. It is one ``for`` loop over the percentage.

4. Troubleshooting
------------------

**``no model.csv``.**
 * *Cause:* the previous lesson never wrote it, or the card was reformatted.
 * *Solution:* run the model lesson once, then come back.

**The answer never changes.**
 * *Cause:* the window is not filling - a sensor leg is loose, so ``analogRead`` returns one
   value forever.
 * *Solution:* watch ``mean`` and ``swing`` in the same line; both frozen means a wiring
   problem.

**The light on the board stays off.**
 * *Cause:* the confidence is below 35 percent, or the labels do not separate well.
 * *Solution:* record more consistent takes, and check the centres from the classifier lesson.

**``swing`` is near zero while your hand moves.**
 * *Cause:* the hand is outside the sensor's range.
 * *Solution:* move within about 10 cm of the sensor.

5. Summary
----------

You can now recognise a gesture while it happens:

* a ring buffer gives you "the last three seconds" without growing
* sample rate and window length must match the training recordings
* confidence turns a bare label into "wave, 88 percent sure"

Next the same features go through a different model - one that outputs probabilities instead of
a distance - and the two answers can be compared.
