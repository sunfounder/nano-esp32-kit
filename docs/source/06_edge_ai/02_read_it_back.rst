.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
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

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the card holding your recordings from the previous lesson
* **no sensor needed** - this sketch only reads files

**Three steps to see it**

#. Put the card back in the expansion board.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Watch the Serial Monitor - the sketch prints one table and stops.

You should see a table with one row per recording, and a ``swing`` column that is small for
``still``, large for ``wave``, and paired with a low ``mean`` for ``cover``.

2. Code
-------

Open the sketch of this lesson, ``nanoesp32code/06_edge_ai/02_read_it_back/02_read_it_back.ino``,
and upload it.

**One thing to notice.** A whole take becomes four numbers, and two of them carry almost all of
the information. ``swing`` is the one that says "something moved here":

.. code:: cpp

   sum += raw;
   if (raw < rawMin) rawMin = raw;
   if (raw > rawMax) rawMax = raw;
   ...
   out->mean  = (float)sum / count;
   out->swing = (float)(rawMax - rawMin);

**The label comes from the filename**, which is why the previous lesson made the name carry it:

.. code:: cpp

   // "still_0001.csv" -> "still"
   while (fileName[i] != 0 && fileName[i] != '_') { out[i] = fileName[i]; i++; }

.. note::

   **Going deeper — only if you are curious.** Nothing here is machine learning yet - it is
   arithmetic on a file. The reason it matters: a classifier never sees the 150 samples, it
   sees the four numbers you chose. Choose badly and no model will save you, which is why the
   table in this lesson is worth staring at before moving on.

.. literalinclude:: ../_code/06_edge_ai/02_read_it_back/02_read_it_back.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - read the table for all three labels
        - ``cover`` has a low ``mean``; ``wave`` has a huge ``swing``; ``still`` is small in both
    *   - rename one ``still`` file to ``cover_0099.csv``
        - the table now has a ``cover`` row with still numbers - a wrong label, visibly wrong
    *   - record a slow wave
        - its ``swing`` is smaller than a fast wave: one label covers a range of behaviour
    *   - delete half your recordings and read again
        - the table gets shorter, but the numbers for the remaining takes do not change

**Then try a challenge.** Add a fifth feature: the mean of the absolute difference between
consecutive samples. It measures how fast the light is changing, which is what a wave is, and
it may separate the gestures better than ``swing`` does.

4. Troubleshooting
------------------

**``0 recordings``.**
 * *Cause:* the files are in a folder on the card, or they are not ``.csv``.
 * *Solution:* keep them in the root of the card, as the recorder writes them.

**The table shows the same number for every ``still`` row.**
 * *Cause:* that is normal - still recordings are genuinely alike. The interesting column is
   ``swing``.

**Some rows are missing.**
 * *Cause:* the sketch keeps at most 60 recordings.
 * *Solution:* raise ``MAX_TAKES``, or read a subset by deleting older files.

**Labels are cut off.**
 * *Cause:* the label buffer is 12 characters and stops at the first underscore.
 * *Solution:* keep labels short and free of underscores.

5. Summary
----------

You can now turn files back into something you can look at:

* four numbers per take is enough to see three gestures apart
* ``swing`` is the movement, ``mean`` is the brightness, and the pair separates them
* a wrong label is visible in the table, which is exactly where you want to catch it

Next the table becomes a classifier: find the centre of each group, and answer with the
nearest one.
