.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
03 Recognise and Keep the Model
===============================

*You will write a classifier in thirty lines: find the centre of each gesture, answer with
whichever centre is closest, and check how often it is right - then keep that classifier on the
card so the next reset loads it instead of training again.*

**What is new here.** The previous lesson gave you a table. This one turns that table into a
decision and gives it a home: a centre per label, a distance that treats the two features equally,
a leave-one-out score, and a ``model.csv`` written to the card. Press RESET and the next run loads
that file instead of training: a model is a small table of numbers you can copy and keep.

In this lesson, you will build:

* a centre for each label, computed from your own recordings
* a distance measure that treats the two features equally, and a leave-one-out test that reports an
  honest accuracy
* a ``model.csv`` written from those centres, and a second run that loads it instead of training

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the card holding your recordings (at least four, ideally ten per label)
* a computer, to open ``model.csv`` afterwards
* **no sensor needed** - this sketch reads files only

**Three steps to see it**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**. The first
   run trains, scores every recording and writes ``model.csv``.
#. Press **RESET** again - now it prints ``model.csv found - loading it, not training`` and the
   model rows.
#. Take the card out and open ``model.csv`` in any text editor.

You should see the three centres clearly apart, one line per recording with its answer, and an
accuracy line such as ``30 of 30 correct - 100%`` before ``model written to /sdcard/model.csv``.
The second run prints the same table from the file, followed by the two spreads. The numbers are
your recordings', so the exact accuracy will differ.

2. Code
-------

Open the sketch of this lesson,
``06_edge_ai/03_recognise_and_keep_the_model/03_recognise_and_keep_the_model.ino``, and upload it.

**One thing to notice.** Training means averaging. Each label's takes are added up, and the
division below turns the sums into its centre in ``(mean, swing)`` space:

.. code:: cpp

   for (uint8_t g = 0; g < groupCount; g++) {
     groups[g].mean  /= groups[g].count;
     groups[g].swing /= groups[g].count;
   }

**Classifying means measuring.** Three lines, and the label is the smallest distance:

.. code:: cpp

   float dm = (mean  - groups[g].mean)  / spreadMean;
   float ds = (swing - groups[g].swing) / spreadSwing;
   float d  = sqrt(dm * dm + ds * ds);

**A model is a table with a header.** The header carries everything a later run needs to classify
the same way:

.. code:: cpp

   fprintf(file, "# label,count,mean,swing,spread_mean,spread_swing\n");
   for (uint8_t g = 0; g < groupCount; g++) {
     fprintf(file, "%s,%u,%.2f,%.2f,%.2f,%.2f\n", groups[g].label, groups[g].count,
             groups[g].mean, groups[g].swing, spreadMean, spreadSwing);
   }

**Loading is a file test.** The sketch does not need a flag to know whether to train: it looks for
the model file. When the probe succeeds, it loads the model and returns:

.. code:: cpp

   FILE *probe = fopen(MODEL_PATH, "r");
   if (probe != nullptr) {
     fclose(probe);
     Serial.println("model.csv found - loading it, not training");
     if (loadModel()) {
       printGroups("the model, as it came off the card:");
       Serial.printf("spreads: mean %.1f, swing %.1f\n", spreadMean, spreadSwing);
       Serial.println();
       Serial.println("Nothing was read from the recordings. The numbers above are the model.");
     } else {
       Serial.println("model.csv is unreadable - delete it and reset");
     }
     return;
   }

.. note::

   **Going deeper — only if you are curious.** The two divisions in ``classify`` are not
   decoration. ``mean`` is in the thousands and ``swing`` in the tens, so without them every
   distance would be decided by ``mean`` alone and ``wave`` - whose ``mean`` is close to ``still`` -
   would never be recognised. Dividing by each feature's spread gives both the same vote. The
   accuracy printed at the end is a **leave-one-out** number: each recording is classified against
   centres built without it, so the model is never tested on something it has already seen. The
   two spreads are stored **inside** the model on purpose: a model that forgets them will classify
   differently after a reload - the classic "normalised during training, forgot during inference"
   bug.

.. literalinclude:: ../_code/06_edge_ai/03_recognise_and_keep_the_model/03_recognise_and_keep_the_model.ino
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
    *   - remove ``/ spreadSwing`` from the ``ds`` line in ``classify``
        - ``wave`` is now classified as ``still``: without scaling, ``mean`` wins everything
    *   - open ``model.csv`` in a text editor
        - three rows: a label, a count, a mean, a swing and two spreads - that is the model
    *   - edit one ``mean`` value by hand and press RESET
        - the loaded model shows your number: nothing validates it, the file is the truth
    *   - delete ``model.csv`` and press RESET
        - it trains again from the recordings - the data is still there
    *   - delete the recordings but keep ``model.csv``
        - it still loads and shows the model: the model no longer needs the data it came from

**Then try a challenge.** Add a ``trained_on`` column holding the date, written from
``__DATE__``. Now the model file records when it was made, which is the first thing you want to
know about a model someone hands you.

4. Troubleshooting
------------------

**only 3 recordings.**
 * *Cause:* the sketch needs at least four takes to say anything useful.
 * *Solution:* record more, at least a few per label.

**Accuracy is very low, under 60 percent.**
 * *Cause:* the labels overlap in ``(mean, swing)`` - usually because "wave" takes were recorded at
   different distances.
 * *Solution:* re-record the gestures consistently; same distance, same speed.

**It trains every time.**
 * *Cause:* ``model.csv`` is not being created - usually the card is read-only or full.
 * *Solution:* check the ``cannot write model.csv`` message, and free some space.

**model.csv is unreadable.**
 * *Cause:* the file was edited into something the parser cannot read.
 * *Solution:* delete it and let the sketch train again; the recordings are untouched.

**The second run gives different answers than the first.**
 * *Cause:* the spreads were not stored, or part of the file is missing.
 * *Solution:* the header must have all six columns - compare with what this sketch writes.

5. Summary
----------

You have written a classifier and kept it on the card, and you know exactly how it works:

* training is averaging, and a model is one point per label plus the spreads
* classifying is measuring distance, after making the features comparable
* the honest way to score it is to hold each example out of its own training
* the model file carries everything a later run needs, so it survives a reset

Next the same features go through a different model - one that outputs probabilities instead of a
distance - and the two answers can be compared.
