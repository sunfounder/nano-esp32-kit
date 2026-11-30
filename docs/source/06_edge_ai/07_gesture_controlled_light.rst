.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
07 Gesture-Controlled Light
===========================

*You will wave at the board and the light comes on - and it stays on, and it does not flicker,
because the sketch waits for four agreeing answers before it believes any of them.*

**What is new here.** The classifier is right most of the time. "Most of the time" is not good
enough for a device: it has to be right **consistently**, and it has to keep its decision while
your hand moves on. This lesson is about turning a prediction into behaviour.

In this lesson, you will build:

* a vote that needs four identical answers in a row before acting
* a hold that keeps the light on for two seconds after the last vote
* the whole chapter running as one small device

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the card with ``model.csv``
* the light sensor on ``A0``, and the on-board LED

**Three steps to see it**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Wave your hand in front of the sensor for a second or two.
#. Stop and watch the on-board light.

You should see ``decided: wave`` and the light come on, then go out about two seconds after you
stop waving.

2. Code
-------

Open the sketch of this lesson,
``nanoesp32code/06_edge_ai/07_gesture_controlled_light/07_gesture_controlled_light.ino``, and
upload it.

**One thing to notice.** One right answer means nothing. The vote is a small counter that
resets the moment the answer changes:

.. code:: cpp

   if (guess == voteLabel) {
     if (voteCount < VOTE_TARGET) voteCount++;
   } else {
     voteLabel = guess;
     voteCount = 1;
   }
   bool decided = (voteCount >= VOTE_TARGET);

**The hold is what makes it feel like a device** rather than a nervous detector - the light
stays on after the gesture has finished:

.. code:: cpp

   bool holdActive = (heldLabel >= 0) && (millis() - heldAt < HOLD_MS);
   bool lightOn = holdActive && (strcmp(groups[heldLabel].label, "wave") == 0);

.. note::

   **Going deeper — only if you are curious.** The vote and the hold are the two cheapest
   filters there are, and almost every real gesture device has them in some form. Raise
   ``VOTE_TARGET`` and the light becomes harder to trigger but almost never flickers; lower it
   and it reacts faster but stutters. There is no correct value - there is a value that suits
   how you use the device, which is why it is a constant at the top of the sketch.

.. literalinclude:: ../_code/06_edge_ai/07_gesture_controlled_light/07_gesture_controlled_light.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - wave once, then stop
        - the light comes on and stays on about two seconds after your hand stops
    *   - ``VOTE_TARGET`` ``4`` → ``1``
        - the light flickers with the classifier - a raw prediction used directly
    *   - ``VOTE_TARGET`` ``4`` → ``12``
        - you have to wave for three seconds before anything happens
    *   - ``HOLD_MS`` ``2000`` → ``200``
        - the light is on only while you keep waving
    *   - change the decision to ``cover`` instead of ``wave``
        - cover the sensor and the light comes on: the label is just a string

**Then try a challenge.** Make a second gesture turn the light off early - cover the sensor
during the hold. It is one more branch on the same ``heldLabel``, and it is how a device
supports "cancel".

4. Troubleshooting
------------------

**Nothing ever decides.**
 * *Cause:* the answers keep changing, so the vote never reaches four.
 * *Solution:* record more consistent takes, or lower ``VOTE_TARGET`` to see the raw behaviour.

**The light turns on when nothing is happening.**
 * *Cause:* a bright window behind you is moving, or a label's centre covers "still".
 * *Solution:* check the ``mean`` and ``swing`` printed on the deciding line.

**The light stays on forever.**
 * *Cause:* ``millis() - heldAt`` overflowed only after 49 days, so this is really a stuck
   label.
 * *Solution:* print ``voteCount`` on every pass; if it is pinned, the input is constant.

**It works, then stops after a reset.**
 * *Cause:* ``model.csv`` is missing, so the model load failed and the sketch is waiting.
 * *Solution:* the Serial Monitor says ``no model.csv``; run the model lesson first.

5. Summary
----------

You have built a device that watches, decides and acts:

* a vote turns an unreliable prediction into a reliable decision
* a hold makes the device feel deliberate instead of twitchy
* the whole chapter is now in one sketch - record, learn, recognise, behave

That is Edge AI on a microcontroller: no cloud, no account, and every number accounted for.
The next chapter sends pictures to a much larger model and asks it what it sees.
