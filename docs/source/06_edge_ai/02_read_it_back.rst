.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _read_it_back:

02 Read It Back
===============

*You will read the recordings back off the card and turn each three second take into four
numbers, printed as a table you can actually look at.*

**What is new here.** 150 readings per take is not data you can reason about - it is a column
of numbers that all look alike. This lesson compresses each take into a handful of
**features**, which is the step that makes everything after it possible.

In this lesson, you will build:

* a reader that finds every CSV on the card and takes the label from the name
* four features per take: mean, minimum, maximum and swing
* a table that shows the three gestures apart, before any model exists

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

No sensor is read in this lesson: the readings are already on the card. The panel and the camera
are on the expansion board but are not used.

**Software Requirements**

Nothing to install: the sketch uses no library beyond the board package, and the card is mounted
by the ``card_setup.h`` that ships in the sketch folder. The board package and pin-numbering
setting are on :doc:`/get_start/first_run`.

**Wiring**

No wiring: the recordings are already on the card. Insert it **label up**; this sketch only reads
the card, and the next one reads it again.

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``06_edge_ai/02_read_it_back/02_read_it_back.ino`` in the code you downloaded.
#. Insert the card with the recordings, **label up**.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Read the table: it prints once, then the sketch stops; press **RESET** to see it again.

**Expected result**

.. code-block:: text

   Read It Back
   card mounted at 400 kHz
   30 recordings

   label      n    mean    min    max  swing
   still      150   2400   2380   2425     45
   wave       150   2365   1751   2997   1246
   cover      150    980    960   1000     40

   Look at the swing column: that is the movement, one number per take.

One row is printed for every recording; one representative row of each label is shown here. The
``n`` column is the number of samples in that take, the three middle columns are the raw light
values, and ``swing`` is ``max - min``. The numbers belong to your recordings, so they will differ.

.. literalinclude:: ../_code/06_edge_ai/02_read_it_back/02_read_it_back.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           card mount -> failed: "card not mounted..." and stop,
                           read every .csv in the root of the card,
                           print the count, the header and one row per recording,
                           print the swing reminder
   loop      ->  nothing: the table is complete when setup() returns

**The rows become four numbers.** Every row is added to a running sum and compared with the
smallest and largest value seen so far:

.. code-block:: cpp

   sum += raw;
   if (raw < rawMin) rawMin = raw;
   if (raw > rawMax) rawMax = raw;
   count++;

After the file, the sums become the feature row of the take:

.. code-block:: cpp

   out->mean    = (float)sum / count;
   out->rawMin  = rawMin;
   out->rawMax  = rawMax;
   out->swing   = (float)(rawMax - rawMin);

**The label is the file name.** The sketch copies the characters before the first underscore, so
``still_0001.csv`` is a ``still`` take and no second label file exists:

.. code-block:: cpp

   size_t i = 0;
   while (fileName[i] != 0 && fileName[i] != '_' && i < outSize - 1) {
     out[i] = fileName[i];
     i++;
   }
   out[i] = 0;

**Only the root of the card is read.** A file counts when its name ends in ``.csv``, and the
sketch stops collecting after ``MAX_TAKES`` recordings:

.. code-block:: cpp

   if (len > 4 && strcasecmp(name + len - 4, ".csv") == 0) {
     if (readTake(name, &takes[takeCount])) {
       takeCount++;
     }
   }

.. figure:: img/feature_row.png
   :width: 100%
   :align: center
   :alt: A 150-sample light recording reduced to its mean, minimum, maximum and swing

   Illustrative: one wave take and the four numbers the sketch keeps.

.. note::

   **Going deeper — only if you are curious.** Nothing here is machine learning yet - it is
   arithmetic on a file. A classifier never sees the 150 samples, it sees the four numbers you
   chose. Choose badly and no model will save you, which is why the table in this lesson is worth
   staring at before moving on.

3. Experiment
-------------

**Vary one thing at a time.** Press RESET after each change and compare the table:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - read the table for all three labels
        - ``cover`` has a low ``mean``; ``wave`` has a huge ``swing``; ``still`` is small in both
    *   - rename one ``still_0001.csv`` to ``cover_0099.csv``, then press RESET
        - the table has a ``cover`` row with still numbers - a wrong label, visibly wrong
    *   - record a slow wave in the previous lesson, then read the table
        - its ``swing`` is smaller than a fast wave: one label covers a range of behaviour
    *   - delete half your recordings, then press RESET
        - the table gets shorter, but the numbers for the remaining takes do not change
    *   - ``MAX_TAKES`` ``60`` → ``5``
        - only five recordings are printed; the sketch keeps the first five it meets

**Try it yourself.** No upload needed. Copy one CSV to a computer, calculate the mean, minimum,
maximum and swing in a spreadsheet, and compare them with the sketch's row. The four numbers are
plain arithmetic on the ``raw`` column, not a hidden calculation.

**Further exercise.** Add a fifth feature: the mean of the absolute difference between
consecutive samples. It measures how fast the light is changing, which is what a wave is, and it
may separate the gestures better than ``swing`` does. Print it as a new column and compare the
three labels.

4. Troubleshooting
------------------

**card not mounted - FAT32? seated? expansion board switched on?**

* **Cause:** the expansion board is switched off, the card is not FAT32, or it is not seated.
* **Solution:** switch the board on, seat a FAT32 card label up, and press RESET.

**0 recordings**

* **Cause:** the CSV files are in a folder on the card, or they do not end in ``.csv``.
* **Solution:** keep them in the root of the card, as the recorder writes them. The sketch then
  prints ``no CSV files - record some with the previous lesson first`` and stops.

**Some rows are missing.**

* **Cause:** the sketch keeps at most 60 recordings in RAM.
* **Solution:** raise ``MAX_TAKES``, or delete older files so the best takes fit under the limit.

**Labels are cut off.**

* **Cause:** the label buffer holds 11 characters and stops at the first underscore.
* **Solution:** keep labels short and free of underscores.

5. Summary
----------

You can now turn files back into something you can look at:

* four numbers per take are enough to see three gestures apart
* ``swing`` is the movement, ``mean`` is the brightness, and the pair separates them
* a wrong label is visible in the table, which is exactly where you want to catch it

Next the table becomes a classifier: find the centre of each group, answer with the nearest one,
and keep that classifier on the card.
