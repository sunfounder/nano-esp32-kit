.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _collect_data_on_the_card:

01 Collect Data on the Card
===========================

*You will press one button and end up with a file: three seconds of light, fifty readings a
second, saved on the card under a name that says what you were doing.*

**What is new here.** Everything before this chapter was about showing or sending a
measurement. This is the first lesson where the recording matters more than the display.
There is no screen, no graph, no cloud - just a CSV file that will be the raw material of
everything else in the chapter.

In this lesson, you will build:

* a recorder that samples the light sensor at 50 Hz for three seconds
* a file named after the label you set, numbering each take so nothing is overwritten
* three sets of recordings - still, wave and cover - that the next lessons will learn from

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
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_phototransistor`
        - \-
    *   - a microSD card, FAT32, in the card slot
        - \-

The resistor is **5.1 kΩ**. The panel and the camera are on the expansion board but are not
used in this lesson: the card and the Serial Monitor are the output.

**Software Requirements**

Nothing to install: the sketch uses no library beyond the board package. The card is mounted
by the ``card_setup.h`` that ships in the sketch folder. The board package and the pin-numbering
setting are on :doc:`/get_start/first_run`.

**Wiring**

The light sensor is the same circuit the earlier light projects used: the resistor turns the
phototransistor's current into a voltage on ``A2``. The card slot and camera are part of the
expansion board; insert the card **label up**.

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - phototransistor, **short** leg
        - the collector
    *   - phototransistor, **long** leg
        - ``A2`` **and** the 5.1 kΩ resistor
        - the emitter; all three in the same row
    *   - other leg of the resistor
        - a ``GND`` socket
        - turns the light-driven current into a voltage

.. image:: /img/wiring/wiring_phototransistor.png
    :width: 100%
    :align: center
    :alt: Phototransistor on A2 with its 5.1 kohm resistor to GND, on the breadboard beside the expansion board

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``06_edge_ai/01_collect_data_on_the_card/01_collect_data_on_the_card.ino`` in the code you
   downloaded.
#. Insert a FAT32 microSD card in the card slot, **label up**.
#. Set ``LABEL`` at the top of the sketch to ``"still"``.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Press **BOOT** once and let go: the sketch records for three seconds, prints a dot every ten
   samples and writes one file. Repeat until you have ten takes. Set ``LABEL`` to ``"wave"`` and
   upload again for the next ten; then ``"cover"`` for the last ten.

**Expected result**

.. code-block:: text

   Collect Data on the Card
   card mounted at 400 kHz
   label = still, press BOOT to record 3000 ms at 50 Hz
   recording still_0001.csv
   ...............
   still_0001.csv: 150 samples

The first three lines come from ``setup()``. The dots are printed during the take, at every tenth
sample. The file has the header ``sample,ms,raw`` and one row per reading; the time column reaches
about 3000. The sample count and the mount speed can differ by a count or a rate; the file name,
the header and the label are what the sketch guarantees.

.. literalinclude:: ../_code/06_edge_ai/01_collect_data_on_the_card/01_collect_data_on_the_card.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           BOOT as an input with pull-up,
                           card mount -> failed: "card not mounted..." and stop,
                           print "label = ..., press BOOT to record ..."
   loop      ->  BOOT LOW?
                   find the first <label>_NNNN.csv that does not exist,
                   fopen("/sdcard/<label>_NNNN.csv", "w"),
                   write the header "sample,ms,raw",
                   for 3 s: read A2 every 20 ms, write one row,
                            print a dot every 10 samples; close the file
                   print "<name>: 150 samples"; go to the next number,
                   wait for BOOT to be released

**The name is the label.** The sketch writes the label into the file name. The next lesson reads
the part before the underscore back, so there is no second place to record what you were doing:

.. code-block:: cpp

   #define LABEL "still"
   snprintf(name, sizeof(name), "%s_%04u.csv", LABEL, fileNumber);

**Nothing is overwritten.** Before opening a file, the sketch checks whether the name is already
on the card and moves to the next number if it is:

.. code-block:: cpp

   while (true) {
     snprintf(name, sizeof(name), "%s_%04u.csv", LABEL, fileNumber);
     snprintf(full, sizeof(full), "/sdcard/%s", name);
     FILE *probe = fopen(full, "r");
     if (probe == nullptr) break;
     fclose(probe);
     fileNumber++;
   }

**One row is a time and a reading.** ``sample`` counts the readings, ``ms`` records when the
reading happened and ``raw`` is the value of ``A2``. The sketch waits on ``millis`` rather than a
plain ``delay``, so the next sample is due 20 ms after the current one even if a write took time:

.. code-block:: cpp

   fprintf(file, "%u,%lu,%d\n", sample, (unsigned long)now, raw);
   if (sample % 10 == 0) Serial.print('.');
   sample++;
   while (millis() - start - now < SAMPLE_MS) delay(1);

.. note::

   **Going deeper — only if you are curious.** ``card_setup.h`` mounts the card the way this board
   wires it - SDMMC in one-bit mode, trying 400 kHz before 4000 kHz. Once it is mounted, the file
   is ordinary C: ``fopen``, ``fprintf``, ``fclose``. A slow card can make the spacing longer and
   the sample count slightly different from 150; the ``ms`` column records the real spacing, and
   the features of the next lesson use only the ``raw`` values.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change, then press BOOT and watch the Serial
Monitor and the card:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - record once with ``LABEL = "still"``
        - ``still_0001.csv`` appears on the card with the header and 150 rows
    *   - open the file in a text editor
        - ``sample,ms,raw`` on the first line, then one reading per row
    *   - set ``LABEL = "wave"``, upload and record
        - a new file, ``wave_0001.csv``; the ``raw`` column jumps up and down
    *   - press BOOT twice without changing anything
        - ``still_0002.csv`` then ``still_0003.csv`` - the earlier file is untouched
    *   - ``RECORD_MS`` ``3000`` → ``1000``
        - about 50 rows instead of 150: a shorter window remembers less

**Try it yourself.** No upload needed. Copy two recordings to a computer and plot ``raw`` against
``ms`` in a spreadsheet. A still take is a fairly flat line; a wave take rises and falls; a cover
take sits lower while your hand is over the sensor.

**Further exercise.** Add a fourth label - ``"tap"`` - and record ten takes. The next lesson will
read it like the other three; run the classifier with four labels and see whether the extra
gesture separates cleanly from ``still``.

4. Troubleshooting
------------------

**card not mounted - FAT32? seated? expansion board switched on?**

* **Cause:** the expansion board is switched off, the card is not FAT32 or it is not seated - the
  card is unpowered when the board is off.
* **Solution:** switch the board on, seat a FAT32 card label up, and press RESET. The sketch prints
  each mount attempt and stops when this line appears.

**cannot create /sdcard/still_0001.csv**

* **Cause:** the card is full or read-only, so the file for this take cannot be opened.
* **Solution:** free some space or use another FAT32 card, then press RESET. The sketch never
  overwrites an existing name; it moves to the next number.

**raw barely changes between still and wave**

* **Cause:** the hand is too far from the sensor, or the room is so bright that the sensor is near
  its limit.
* **Solution:** wave within about 10 cm of the sensor and keep the light behind your hand.

**The files have the wrong label.**

* **Cause:** ``LABEL`` was not changed before the take; the label lives in the file name.
* **Solution:** set ``LABEL``, upload again and record the group. To fix existing files, rename them
  to the right label; the next lesson reads the name before the underscore.

**The rows are not evenly spaced in time.**

* **Cause:** a card write can take longer than one 20 ms sample, so the loop takes the next reading
  when the write finishes.
* **Solution:** nothing to fix here. The ``ms`` column records the real spacing, and the features
  of the next lesson use only the ``raw`` values.

5. Summary
----------

You can now turn a moment into data:

* a labelled recording is a file, and its name carries the label
* a take is 50 Hz for three seconds, with a time and a reading on every row
* pressing BOOT again adds the next number instead of replacing an earlier file

Next the recordings come back off the card, and 150 numbers per take become four.
