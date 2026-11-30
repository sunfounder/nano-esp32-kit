.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
03 Recognise by Distance
========================

*You will write a classifier in thirty lines: find the centre of each gesture, then answer with
whichever centre is closest - and check how often it is right.*

**What is new here.** The previous lesson gave you a table. This one turns that table into a
decision. It is the moment the chapter's promise ("the board starts to decide") becomes true,
and the arithmetic is short enough to read out loud.

In this lesson, you will build:

* a centre for each label, computed from your own recordings
* a distance measure that treats the two features equally
* a leave-one-out test that reports an honest accuracy in percent

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the card holding your recordings (at least four, ideally ten per label)
* **no sensor needed** - this sketch reads files only

**Three steps to see it**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Watch the centres print first, then one line per recording.
#. Read the last line: ``N of M correct``.

You should see the three centres clearly apart, and most recordings classified as their own
label.

2. Code
-------

Open the sketch of this lesson,
``nanoesp32code/06_edge_ai/03_recognise_by_distance/03_recognise_by_distance.ino``, and upload
it.

**One thing to notice.** Training means averaging. Each label gets one point in
``(mean, swing)`` space, and that point is the average of its recordings:

.. code:: cpp

   groups[found].mean  += takes[i].mean;
   groups[found].swing += takes[i].swing;
   ...
   groups[g].mean  /= groups[g].count;

**Classifying means measuring.** Three lines, and the label is the smallest distance:

.. code:: cpp

   float dm = (mean  - groups[g].mean)  / spreadMean;
   float ds = (swing - groups[g].swing) / spreadSwing;
   float d  = sqrt(dm * dm + ds * ds);

.. note::

   **Going deeper — only if you are curious.** The two divisions are not decoration. ``mean``
   is in the thousands and ``swing`` in the tens, so without them every distance would be
   decided by ``mean`` alone and ``wave`` - whose ``mean`` is close to ``still`` - would never
   be recognised. Dividing by each feature's spread gives both the same vote, which is the
   whole trick. The accuracy printed at the end is a **leave-one-out** number: each recording
   is classified against centres built without it, so the model is never tested on something
   it has already seen.

.. literalinclude:: ../_code/06_edge_ai/03_recognise_by_distance/03_recognise_by_distance.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - read the accuracy line
        - with ten takes per label it is usually 90 percent or better
    *   - set ``spreadSwing = 1`` in the code
        - ``wave`` is now classified as ``still``: without scaling, ``mean`` wins everything
    *   - record three more ``wave`` takes and read again
        - the ``wave`` centre moves, and one previously wrong take may now be right
    *   - record only three takes per label and read again
        - dozens of wrong answers: with three examples, one odd take drags the centre

**Then try a challenge.** Add a third feature (the fastest change, from the previous
lesson's challenge) and see whether the accuracy improves. If it does not, that is also a
result: more features are not automatically better.

4. Troubleshooting
------------------

**``only 3 recordings``.**
 * *Cause:* the sketch needs at least four takes to say anything useful.
 * *Solution:* record more, at least a few per label.

**Accuracy is very low, under 60 percent.**
 * *Cause:* the labels overlap in ``(mean, swing)`` - usually because "wave" takes were
   recorded at different distances.
 * *Solution:* re-record the gestures consistently; same distance, same speed.

**Everything is classified as ``cover``.**
 * *Cause:* one label's centre sits in the middle and swallows the others.
 * *Solution:* look at the centres printed above the results - if two are close, the data is
   the problem, not the maths.

**The accuracy changes every time you reset.**
 * *Cause:* new recordings were added between runs.
 * *Solution:* that is expected; the model is rebuilt from whatever is on the card.

5. Summary
----------

You have written a classifier, and you know exactly how it works:

* training is averaging, and a model is one point per label
* classifying is measuring distance, after making the features comparable
* the honest way to score it is to hold each example out of its own training

Next the model leaves the sketch: it is written to the card as a file, so it survives a reset.
