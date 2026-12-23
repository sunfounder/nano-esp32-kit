.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _recognise_and_keep_the_model:

03 Recognise and Keep the Model
===============================

*You will write a classifier in thirty lines: find the centre of each gesture, answer with
whichever centre is closest, check how often it is right - and keep that classifier on the card
so the next reset loads it instead of training again.*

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

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32 + Nano ESP32 Camera Extension Board
        - \-
    *   - the microSD card holding your recordings from the previous lesson
        - \-
    *   - a computer, to open ``model.csv`` afterwards
        - \-

No sensor is read in this lesson; the recordings are already on the card. The panel and the camera
are on the expansion board but are not used.

**Software Requirements**

Nothing to install: the sketch uses no library beyond the board package, and the card is mounted
by the ``card_setup.h`` that ships in the sketch folder. The board package and pin-numbering
setting are on :doc:`/get_start/first_run`.

**Wiring**

No wiring: the sketch reads the card. Insert it **label up**; the panel and the camera stay unused
in this lesson.

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``06_edge_ai/03_recognise_and_keep_the_model/03_recognise_and_keep_the_model.ino`` in the code
   you downloaded.
#. Insert the card with your recordings, **label up**.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**. The first run trains, scores the recordings and
   writes ``model.csv``.
#. Press **RESET** again. The sketch finds the file, loads it and prints the saved model instead of
   training.

**Expected result**

.. code-block:: text

   Recognise and Keep the Model
   card mounted at 400 kHz
   trained from the recordings:
   label        n     mean   swing
   still       10   2400     45
   wave        10   2365   1246
   cover       10    980     40

   classifying every recording, one at a time:
     still      -> still      ok
     still      -> still      ok
     wave       -> wave       ok
     wave       -> wave       ok
     cover      -> cover      ok
     cover      -> cover      ok
   30 of 30 correct - 100%
   This is a classifier. No library, and it works.
   model written to /sdcard/model.csv

   Open model.csv on a computer. That file is the model.
   Press RESET now: the sketch will load it instead of training.

The sketch prints one line per recording; six of the 30 lines are shown here. The accuracy, the
sample counts and the feature values belong to your recordings. On the second run the output
starts the same way and then reads:

.. code-block:: text

   model.csv found - loading it, not training
   the model, as it came off the card:
   label        n     mean   swing
   still       10   2400     45
   wave        10   2365   1246
   cover       10    980     40
   spreads: mean 710.0, swing 603.0

   Nothing was read from the recordings. The numbers above are the model.

.. literalinclude:: ../_code/06_edge_ai/03_recognise_and_keep_the_model/03_recognise_and_keep_the_model.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           card mount -> failed: "card not mounted..." and stop,
                           model.csv exists?
                             yes: load it, print the saved rows and the spreads, stop
                             no : read the takes; fewer than 4: "only ... recordings", stop
                                  train: average each label, find the two spreads,
                                  print the groups,
                                  classify each recording against centres without it,
                                  print the accuracy; save model.csv; ask for RESET,
                                  then stop
   loop      ->  nothing

**Training is averaging.** Each take is added to its label's running sum, then the sums are
divided by the number of takes:

.. code-block:: cpp

   for (uint8_t g = 0; g < groupCount; g++) {
     groups[g].mean  /= groups[g].count;
     groups[g].swing /= groups[g].count;
   }

**Classifying is measuring distance.** The features are divided by their spreads before the
distance is taken, so ``mean`` and ``swing`` get an equal vote:

.. code-block:: cpp

   float dm = (mean  - groups[g].mean)  / spreadMean;
   float ds = (swing - groups[g].swing) / spreadSwing;
   float d  = sqrt(dm * dm + ds * ds);

The label with the smallest ``d`` wins. The two features do not share a scale: ``mean`` is in the
thousands, while ``swing`` can be a few tens or over a thousand. The division by each spread gives
both a comparable vote; without it, whichever feature has the larger raw range dominates the
distance.

**The score is leave-one-out.** The sketch cannot test the model on the takes it was trained on
and call that honest, so it rebuilds each centre without the recording being tested:

.. code-block:: cpp

   groups[g].mean  = (groups[g].mean  * groups[g].count - takes[i].mean)
                     / (groups[g].count - 1);
   groups[g].swing = (groups[g].swing * groups[g].count - takes[i].swing)
                     / (groups[g].count - 1);

It then classifies the held-out take and counts a hit when the answer matches its label. The
accuracy printed at the end is that number.

**A model is a table with a header.** The header carries the two spreads, so a later run can
classify the same way:

.. code-block:: cpp

   fprintf(file, "# label,count,mean,swing,spread_mean,spread_swing\n");
   for (uint8_t g = 0; g < groupCount; g++) {
     fprintf(file, "%s,%u,%.2f,%.2f,%.2f,%.2f\n", groups[g].label, groups[g].count,
             groups[g].mean, groups[g].swing, spreadMean, spreadSwing);
   }

The file on the card looks like this; the numbers are the ones from the run above:

.. code-block:: text

   # label,count,mean,swing,spread_mean,spread_swing
   still,10,2400.00,45.00,710.00,603.00
   wave,10,2365.00,1246.00,710.00,603.00
   cover,10,980.00,40.00,710.00,603.00

**Loading is a file test.** The sketch does not need a flag to know whether to train: it looks for
the model file. When the probe succeeds, it loads the model and returns:

.. code-block:: cpp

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

.. figure:: img/centres.png
   :width: 100%
   :align: center
   :alt: Three gesture centres in mean and swing space, with a held-out wave take and its distances

   Illustrative: the classifier uses mean and swing; the sketch also prints min and max.

.. note::

   **Going deeper — only if you are curious.** The two spreads are stored inside the model on
   purpose: a model that forgets them will classify differently after a reload - the classic
   "normalised during training, forgot during inference" bug. The leave-one-out loop restores
   the centres after every recording, so the groups left at the end are the trained model, not
   the last held-out variant.

3. Experiment
-------------

**Vary one thing at a time.** Press RESET after each change and read the monitor:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - read the accuracy line
        - with ten takes per label and consistent gestures it is usually above 90 percent
    *   - remove ``/ spreadSwing`` from the ``ds`` line in ``classify``
        - the leave-one-out accuracy may drop; the ``WRONG`` lines show which labels were affected,
          because the feature with the larger raw range now dominates the distance
    *   - open ``model.csv`` in a text editor
        - three rows: a label, a count, a mean, a swing and two spreads - that is the model
    *   - edit one ``mean`` value by hand and press RESET
        - the loaded model shows your number: nothing validates it, the file is the truth
    *   - delete ``model.csv`` and press RESET
        - it trains again from the recordings - the data is still there
    *   - delete the recordings but keep ``model.csv``
        - it still loads and shows the model: the model no longer needs the data it came from

**Try it yourself.** No upload needed. Compare the rows of ``model.csv`` with the numbers the
sketch printed. Every entry in the file is one of the values from the run - the file is the same
table, not a copy with hidden extras.

**Further exercise.** Add a ``trained_on`` column holding the date, written from ``__DATE__``.
Now the model file records when it was made, which is the first thing you want to know about a
model someone hands you.

4. Troubleshooting
------------------

**only 3 recordings - record some first**

* **Cause:** the sketch needs at least four takes before it can build a centre.
* **Solution:** record more takes, a few per label; ten per label is a good target.

**Accuracy is very low, under 60 percent.**

* **Cause:** the labels overlap in ``(mean, swing)`` - usually because "wave" takes were recorded at
  different distances.
* **Solution:** re-record the gestures consistently; same distance, same speed. Delete the old
  ``model.csv`` and press RESET after changing the recordings; otherwise the old file keeps loading
  instead of retraining.

**cannot write model.csv**

* **Cause:** the card is full or read-only, so the file cannot be created.
* **Solution:** free some space or use another FAT32 card, then press RESET. Until the file exists,
  every run trains again.

**model.csv is unreadable - delete it and reset**

* **Cause:** the file was edited into something the parser cannot read.
* **Solution:** delete it and let the sketch train again; the recordings are untouched.

**The second run prints different rows than the first.**

* **Cause:** the file on the card has been edited, so the loaded model is not the one the first run
  wrote.
* **Solution:** delete ``model.csv`` and press RESET to train once more; the loaded run is the file,
  not a memory of the training run.

5. Summary
----------

You have written a classifier and kept it on the card, and you know exactly how it works:

* training is averaging, and a model is one point per label plus the spreads
* classifying is measuring distance, after making the features comparable
* the honest way to score it is to hold each example out of its own training
* the model file carries everything a later run needs, so it survives a reset

Next the same features go through a different model - one that outputs probabilities instead of a
distance - and the two answers can be compared.
