.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _from_the_card_to_the_studio:

08 From the Card to the Studio
==============================

*You will take the three-second light-sensor recordings off the card to Edge Impulse Studio and
see them arrive as a labelled dataset: still, wave and cover.*

**What is new here.** Everything so far in this chapter happened on the board: the recording, the
features, the classifier, the model. Edge Impulse Studio is a training platform that runs in a
browser. The recordings go to it as data, and the window, the features and the model are set up
there instead of written in C++. This lesson is the first half of that: getting the data in, and
getting it labelled.

In this lesson, you will build:

* copy the CSV recordings off the card onto a computer
* a free Edge Impulse project of your own
* a dataset of the three gestures, each recording labelled

1. Setup
--------

**What You Need**

* the micro SD card from the previous lessons, with the ``still_*.csv``, ``wave_*.csv`` and
  ``cover_*.csv`` recordings on it - each one three seconds of light readings from ``A2``, the
  sensor of the first lesson in this chapter; no microphone is involved
* a computer with a browser, and a way to read the card

**Software Requirements**

A free Edge Impulse account, used at https://studio.edgeimpulse.com . This is the one part of the
chapter that needs an account and an internet connection; the recording and the inference stay on
the board.

**Copying the files**

#. Take the card out of the board, put it into the computer, and copy the CSV files into a folder.
#. Rename every file so that the label is the part of the name before the first dot:
   ``still_0001.csv`` becomes ``still.0001.csv``, ``wave_0001.csv`` becomes ``wave.0001.csv``, and
   so on. Edge Impulse reads the label from the file name, and it stops at the first character that
   is not a letter, a digit, a space, a dash or an underscore. The underscore in ``still_0001`` is
   one of those characters, so without the dot the label would be ``still_0001``.

2. Code
-------

#. Sign in at https://studio.edgeimpulse.com - create the free account first if you have none - and
   create a project, with a name such as ``gestures``.
#. A **Welcome** dialog opens over the new project and offers two ready-made use cases, *Audio
   detection* and *Image classification*. Neither fits recordings you already have: choose the
   small **Or, get started manually** link at the bottom left of the dialog, and close it.

   .. figure:: img/ei_welcome.png
       :width: 70%
       :align: center
       :alt: The Edge Impulse Welcome dialog, with the Or, get started manually link boxed in red

#. In the sidebar, open **Data acquisition**, then the **CSV Wizard** tab. This is done once: it
   tells the platform how to read your CSV, and the answer is kept for every later upload.
   Upload one recording, ``still.0001.csv``, as the reference file, then answer the five screens:
   * the file is comma separated and has a header row;
   * it is time-series data, the timestamp column is ``ms``, and the frequency is 50 Hz;
   * the value column is ``raw`` (there is no label column - the label is the file name);
   * the sample length limit is 3000 ms, which is one file.
#. Back in **Data acquisition**, press the uploader button, select the folder that holds every
   recording, upload it into the **Training** category, and confirm. The **Add existing data**
   button on the Dashboard opens the same uploader.

**Expected result**

The **Dataset** tab now lists three labels - ``still``, ``wave``, ``cover`` - with ten recordings
each, and a duration of 3.0 s beside every one. Clicking a recording opens its waveform: one line
of one hundred and fifty points. The numbers are the raw light readings of your own room, so your
waveform will not match anyone else's.

A recording, as the sketch of the first lesson wrote it, looks like this:

.. code-block:: text

   sample,ms,raw
   0,0,412
   1,20,417
   2,40,409
   3,60,414

The ``sample`` column is the row number and the platform ignores it; ``ms`` is the timestamp and
``raw`` is the value. Three seconds at 50 Hz is one hundred and fifty rows after the header.

**Program flow**

.. code-block:: text

   card  ->  computer folder  ->  renamed still.0001.csv
         ->  CSV Wizard (once): comma, header, ms as time, raw as value, 50 Hz, 3000 ms
         ->  Upload data  ->  Training  ->  dataset: still / wave / cover

**The label is the file name.** There is no label column in the file, because the first lesson of
this chapter put the label there instead: ``LABEL`` went into the name, and the name was kept on
the card. That is the same "one take, one label" idea a platform asks you to deliver in a column
instead:

.. code-block:: cpp

   const char *LABEL = "still";      // still / wave / cover - the label goes into the name
   const uint16_t RECORD_MS = 3000;  // how long one take lasts
   const uint16_t SAMPLE_MS = 20;    // 20 ms = 50 samples per second

**The CSV is read once, by a configuration.** The wizard is not a setting of one file: it writes a
configuration that every later upload uses. One recording was analysed in the wizard, thirty were
uploaded with that same answer, and adding the tenth take of ``cover`` tomorrow costs no wizard at
all.

**The sample length is the window you will meet next.** Three thousand milliseconds at 50 Hz is
150 points, and the single file on the card is exactly that long. A longer file would be cut into
several samples of that length; a shorter one would be refused - which is the shape of the next
lesson, where the impulse needs a window and every sample has to be at least one window long.

3. Experiment
-------------

**Vary one thing at a time.** Each change is made in the browser, not on the board:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - upload one file left as ``still_0001.csv``
        - a fourth label appears, ``still_0001``: the label is the file name up to the first dot,
          and the underscore does not stop it
    *   - upload five files into the **Testing** category
        - the dataset split shows them there; the counts of the two categories no longer match
    *   - run the wizard again with a 1500 ms limit, then upload one file
        - it is cut into two samples of 1.5 s: a limit shorter than the file splits it
    *   - record and upload ten more ``cover`` takes
        - the label counts move: how balanced they are is what the next lesson will train on

**Try it yourself.** No upload needed. Open one of the CSV files in a text editor: one header line
and 150 rows, with ``ms`` climbing in steps of 20 and ``raw`` moving with your hand. That column is
the whole dataset of this chapter - nothing else the board measured is in it.

**Further exercise.** Record ten takes of a fourth gesture and upload them. No wizard is needed the
second time: the configuration is already there, and the platform reads the new files exactly as it
read the old ones.

4. Troubleshooting
------------------

**The upload finishes, but the dataset stays empty.**

* **Cause:** the CSV Wizard was never finished, so the platform does not know what the columns are,
  or the sample length limit is longer than the recording.
* **Solution:** run the CSV Wizard on one recording first, and set the limit to 3000 ms.

**Each sample arrived with a label like ``still_0001``.**

* **Cause:** the file name was uploaded as it was on the card. The label runs to the first dot;
  the underscore is part of a label.
* **Solution:** rename the file to ``still.0001.csv`` and upload it again; then delete the wrong
  sample.

**A sample shows about 1.5 s instead of 3 s.**

* **Cause:** the wizard was told 100 Hz in the frequency field instead of 50 Hz, so 150 rows count
  as one and a half seconds.
* **Solution:** run the wizard again and set the frequency to 50 Hz.

**The wizard will not finish without choosing a label column.**

* **Cause:** the recordings have no label column; their labels live in the file names.
* **Solution:** leave the label column unset if the screen allows it; otherwise label the samples
  afterwards, one label per group, from the Dataset tab.

5. Summary
----------

The recordings are now a dataset on a training platform:

* a dataset is the recordings plus their labels; Edge Impulse takes the label from the file name
* the CSV Wizard map is written once and used by every later upload
* three seconds at 50 Hz is 150 rows, and that length is what a window will be next

Next the project gets an impulse: a window, a processing block and a learning block, chosen and
trained in the browser.
