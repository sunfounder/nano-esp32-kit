.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
04 The Model Is Just Numbers
============================

*You will write the model to the card, press RESET, and watch the board load it instead of
training - then open the file in a text editor and see that it is six numbers.*

**What is new here.** Until now the model existed only while the board was running. This
lesson gives it a home. It is the lesson where "model" stops being a word for something
mysterious and becomes a small text file you can copy.

In this lesson, you will build:

* a ``model.csv`` written from the centres the previous lesson computed
* a second run that skips training entirely and loads the file
* a model that also carries the two spreads, because they belong to it

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the card with your recordings
* a computer, to open ``model.csv`` afterwards

**Three steps to see it**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. The first run prints ``model written to /sdcard/model.csv``.
#. Press **RESET** again - now it prints ``model.csv found - loading it, not training``.

Then take the card out and open ``model.csv`` in any text editor.

2. Code
-------

Open the sketch of this lesson,
``nanoesp32code/06_edge_ai/04_the_model_is_just_numbers/04_the_model_is_just_numbers.ino``,
and upload it.

**One thing to notice.** A model is a table with a header, and the header carries everything a
later run needs to classify the same way:

.. code:: cpp

   fprintf(file, "# label,count,mean,swing,spread_mean,spread_swing\n");
   for (uint8_t g = 0; g < groupCount; g++) {
     fprintf(file, "%s,%u,%.2f,%.2f,%.2f,%.2f\n", groups[g].label, groups[g].count,
             groups[g].mean, groups[g].swing, spreadMean, spreadSwing);
   }

**Loading is the same shape.** Opening the file is the whole test for "do I need to train?":

.. code:: cpp

   FILE *probe = fopen(MODEL_PATH, "r");
   if (probe != nullptr) {
     fclose(probe);
     Serial.println("model.csv found - loading it, not training");
     loadModel();
     return;
   }

.. note::

   **Going deeper — only if you are curious.** The two spreads are stored **inside** the model
   on purpose. They were computed from the training data, and a model that forgets them will
   classify differently after a reload - the classic "normalised during training, forgot during
   inference" bug. Everything a model needs to answer must live in the model file, and that
   includes the scaling it was trained with.

.. literalinclude:: ../_code/06_edge_ai/04_the_model_is_just_numbers/04_the_model_is_just_numbers.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - open ``model.csv`` in a text editor
        - three rows: a label, a count, a mean, a swing and two spreads - that is the model
    *   - edit one ``mean`` value by hand and press RESET
        - the loaded model shows your number: nothing validates it, the file is the truth
    *   - delete ``model.csv`` and press RESET
        - it trains again from the recordings - the data is still there
    *   - delete the recordings but keep ``model.csv``
        - it still loads and classifies: the model no longer needs the data it came from

**Then try a challenge.** Add a ``trained_on`` column holding the date, written from
``__DATE__``. Now the model file records when it was made, which is the first thing you want
to know about a model someone hands you.

4. Troubleshooting
------------------

**It trains every time.**
 * *Cause:* ``model.csv`` is not being created - usually the card is read-only or full.
 * *Solution:* check the ``cannot write model.csv`` message, and free some space.

**``model.csv is unreadable``.**
 * *Cause:* the file was edited into something the parser cannot read.
 * *Solution:* delete it and let the sketch train again; the recordings are untouched.

**The second run gives different answers than the first.**
 * *Cause:* the spreads were not stored, or part of the file is missing.
 * *Solution:* the header must have all six columns - compare with what this sketch writes.

**The numbers look rounded.**
 * *Cause:* ``%.2f`` in the file. Two decimals is plenty for values in the thousands.
 * *Solution:* widen the format if you want more, but it changes nothing in practice.

5. Summary
----------

You can now save and load a model, and you know what is inside one:

* a model is a table of numbers produced from data
* everything needed to classify must be in the file, including the scaling
* a model without its data still works - which is why models can be shared

Next the model is used on live readings instead of files: the board recognises what you are
doing while you do it.
