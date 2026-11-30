.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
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

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* a micro SD card, FAT32
* light sensor (photoresistor) and a 10 kΩ resistor

**Three steps to see it**

#. Light sensor: one leg to ``3V3``, the other to ``A0`` and to 10 kΩ to ``GND``.
#. Set ``LABEL`` at the top of the sketch - ``"still"`` to begin with.
#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.

You should see ``card mounted at 400 kHz`` and a line telling you which label is armed.

.. note::

   The panel is not used in this chapter at all, which is deliberate: the light sensor sits on
   ``A0``, and from the display chapter on that pin belongs to the screen. With the screen out
   of the way, ``A0`` is free.

.. note::

   **Why ``A0`` is free here.** This chapter uses no panel and no Wi-Fi, which is what makes
   ``A0`` available again. It is also the best choice: ``A0`` is GPIO 1 on the chip's first
   analog unit, so it would even keep working if a later version of this sketch joined a
   network.

2. Code
-------

Open the sketch of this lesson,
``nanoesp32code/06_edge_ai/01_collect_data_on_the_card/01_collect_data_on_the_card.ino``, and
upload it.

**One thing to notice.** The name of the file **is** the label. There is no second place to
record what you were doing, which is why the label is the first thing in the sketch:

.. code:: cpp

   const char *LABEL = "still";
   snprintf(name, sizeof(name), "%s_%04u.csv", LABEL, fileNumber);

**Nothing is ever overwritten.** Before writing, the sketch looks for a free name and counts
up until it finds one, so ten presses of BOOT give you ten files:

.. code:: cpp

   snprintf(full, sizeof(full), "/sdcard/%s", name);
   FILE *probe = fopen(full, "r");
   if (probe == nullptr) break;     // the name is free
   fclose(probe);
   fileNumber++;

.. note::

   **Going deeper — only if you are curious.** ``card_setup.h`` mounts the card the way this
   board is wired - SDMMC in one-bit mode, retrying at 400 kHz before 4000 kHz - and then
   everything is plain C: ``fopen``, ``fprintf``, ``fclose``. The sampling loop waits on
   ``millis`` rather than ``delay`` so the interval stays 20 ms even though a write takes a
   variable amount of time.

.. literalinclude:: ../_code/06_edge_ai/01_collect_data_on_the_card/01_collect_data_on_the_card.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - record once with ``LABEL = "still"``
        - ``still_0001.csv`` appears on the card with 150 rows
    *   - open the file on a computer
        - two numbers per row: the time in ms and the raw light value
    *   - set ``LABEL = "wave"`` and record with your hand moving
        - a new file, and the ``raw`` column jumps up and down
    *   - press BOOT twice without changing anything
        - ``still_0002.csv`` then ``still_0003.csv`` - nothing is replaced
    *   - ``RECORD_MS`` ``3000`` → ``1000``
        - 50 rows instead of 150: a shorter window remembers less

**Then try a challenge.** Record ten takes of each of the three gestures. Ten is not a
formality - with three takes per label, one bad take is a third of your data. The next lessons
work better the more consistent your recordings are.

4. Troubleshooting
------------------

**``card not mounted``.**
 * *Cause:* the expansion board is switched off, or the card is not FAT32.
 * *Solution:* switch it on and press RESET; the sketch prints the reason for each attempt.

**The file appears but has one row.**
 * *Cause:* BOOT was released immediately, so the take ended at once.
 * *Solution:* press and hold during the dots, then release after ``samples`` is printed.

**``raw`` barely changes between still and wave.**
 * *Cause:* your hand was too far from the sensor, or the room is very bright.
 * *Solution:* move the hand within 10 cm of the sensor while waving.

**The rows are not evenly spaced in time.**
 * *Cause:* a card write is slower than one sample and the loop is not perfectly timed.
 * *Solution:* harmless here - the features only use the ``raw`` column, never the timing.

5. Summary
----------

You can now turn a moment into data:

* a labelled recording is a file, and its name carries the label
* 50 Hz for three seconds is a shape you can look at later
* consistent recordings matter more than clever code

Next the recordings come back off the card, and 150 numbers per take become four.
