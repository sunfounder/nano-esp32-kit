.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _from_the_card_to_the_studio:

08 From the Card to the Studio
==============================

*You will record three seconds of the light sensor ten times per gesture on the card, and see the
takes arrive in Edge Impulse Studio as a labelled dataset: still, wave and cover.*

**What is new here.** Everything before this point of the chapter happened on the board. Edge
Impulse Studio is a training platform that runs in a browser: the recordings go to it as data, and
the window, the features and the model are set up there instead of written in C++. This lesson
records the takes and hands them over, and it is complete on its own - the wiring, the recorder and
the upload are all here.

In this lesson, you will build:

* ten three-second takes of each gesture on the card
* a free Edge Impulse project of your own
* a dataset of the three gestures, each take labelled

.. figure:: img/ei_flow.png
    :width: 100%
    :align: center
    :alt: Flowchart: on the board, set LABEL, upload and press BOOT ten times to write the takes to the card; move the files to the computer; in the browser create a project, run the CSV Wizard once, upload the folder into Training, and the dataset lists three labels.

    The whole lesson in eight steps: the four that run on the board and the four that run in a
    browser.

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* a micro SD card, FAT32
* light sensor (phototransistor) and a 5.1 kΩ resistor
* breadboard and jumper wires
* a computer with a card slot and a browser

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** as the Get Started pages describe - the board package
and that library. On the computer you need nothing but a browser: a free Edge Impulse account at
https://studio.edgeimpulse.com is the one part of the chapter with a sign-up, and the recording stays
on the board.

**Wiring**

A phototransistor from ``3V3`` to ``A2``: the **short** leg is the collector and goes to ``3V3``,
the **long** leg goes to ``A2`` and to a **5.1 kohm** resistor whose other end reaches ``GND``. The
sketch reads the voltage at that junction.

.. image:: /img/wiring/wiring_realtime_chart.png
    :width: 100%
    :align: center
    :alt: Breadboard with the phototransistor and its 5.1 kohm resistor, wired to 3V3, A2 and GND

**Configuring the sketch**

``LABEL`` at the top of the sketch names the gesture - ``"still"``, ``"wave"`` or ``"cover"`` - and
becomes the name the files carry.

**Running the project**

#. Open the sketch: **File > Open**, then
   ``06_edge_ai/08_from_the_card_to_the_studio/08_from_the_card_to_the_studio.ino``.
#. Set ``LABEL`` to ``"still"``, switch the expansion board **off**, upload, switch it **on**, then
   press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Press **BOOT** ten times. Each press records three seconds; keep your hand away from the sensor
   for ``still``.
#. Set ``LABEL`` to ``"wave"``, upload again, and press BOOT ten times waving your hand across the
   sensor. Then ``"cover"``, ten more times with your hand over it.
#. Take the card out of the board and put it into the computer.

**Expected result**

.. code-block:: text

   From the Card to the Studio
   card mounted at 400 kHz
   label = still, press BOOT to record 3000 ms at 50 Hz
   recording still.0001.csv
   ...............
   still.0001.csv: 150 samples

Fifteen dots, one for every tenth sample, and the count after them: three seconds at 50 Hz is 150
rows. Ten presses give ten files, ``still.0001.csv`` to ``still.0010.csv``, and the other two labels
get theirs the same way. The light numbers are your room's, so they will not match another board's.

2. Code
-------

.. literalinclude:: ../_code/06_edge_ai/08_from_the_card_to_the_studio/08_from_the_card_to_the_studio.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           mount the card, print the label and the sample rate
   loop      ->  BOOT held?  find a free name, write the header,
                             read A2 every 20 ms for 3000 ms, write sample,ms,raw,
                             close the file, print the count
             no: wait

**Three seconds at fifty hertz.** The two constants under the label set what a take is. A header
line, then one row per sample, and the row carries three things: the sample number, the moment in
milliseconds, and the raw reading:

.. code-block:: cpp

   const uint16_t RECORD_MS = 3000;  // how long one take lasts
   const uint16_t SAMPLE_MS = 20;    // 20 ms = 50 samples per second

   fprintf(file, "%u,%lu,%d\n", sample, (unsigned long)now, raw);

**The name carries the dot.** The file name is written by one line, and the dot in it is not a
typing habit:

.. code-block:: cpp

   snprintf(name, sizeof(name), "%s.%04u.csv", LABEL, fileNumber);

Edge Impulse reads the label from a file name up to the first character that is not a letter, a
digit, a space, a dash or an underscore. ``still.0001.csv`` stops at the dot, so the label is
``still``. The form with an underscore, ``still_0001.csv``, keeps the underscore inside the label
and would arrive as ``still_0001``. If your recordings came from an earlier lesson of this chapter,
rename the underscore to a dot before uploading.

**Nothing is ever overwritten.** Before writing, the sketch looks for a free name and counts up
until it finds one, so ten presses of BOOT give ten files:

.. code-block:: cpp

   snprintf(full, sizeof(full), "/sdcard/%s", name);
   FILE *probe = fopen(full, "r");
   if (probe == nullptr) break;     // the name is free
   fclose(probe);
   fileNumber++;

**Taking the files to the Studio**

#. Sign in at https://studio.edgeimpulse.com - create the free account first if you have none - and
   create a new project, with a name such as ``gestures``.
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

**What the Studio shows**

The **Dataset** tab lists three labels - ``still``, ``wave``, ``cover`` - with ten recordings each,
and a duration of 3.0 s beside every one. Clicking a recording opens its waveform: one line of one
hundred and fifty points. The numbers are the raw light readings of your own room, so your waveform
will not match anyone else's. A recording, as the sketch wrote it, looks like this:

.. code-block:: text

   sample,ms,raw
   0,0,412
   1,20,417
   2,40,409
   3,60,414

The ``sample`` column is the row number and the platform ignores it; ``ms`` is the timestamp and
``raw`` is the value.

**Where the data goes**

.. code-block:: text

   card  ->  computer folder  ->  still.0001.csv
         ->  CSV Wizard (once): comma, header, ms as time, raw as value, 50 Hz, 3000 ms
         ->  Upload data  ->  Training  ->  dataset: still / wave / cover

**The CSV is read once, by a configuration.** The wizard is not a setting of one file: it writes a
configuration that every later upload uses. One recording was analysed in the wizard, thirty were
uploaded with that same answer, and adding the tenth take of ``cover`` tomorrow costs no wizard at
all.

**The sample length is the window you will meet next.** Three thousand milliseconds at 50 Hz is
150 points, and the file on the card is exactly that long. A longer file would be cut into several
samples of that length; a shorter one would be refused - which is the shape of the next lesson,
where the impulse needs a window and every sample has to be at least one window long.

3. Experiment
-------------

**Vary one thing at a time.** The first row is on the board, the rest in the browser:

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

**``card not mounted - FAT32? seated? expansion board switched on?`` appears.**

* **Cause:** the expansion board is switched off, or the card is not FAT32.
* **Solution:** switch it on and press RESET; the sketch prints the reason for each attempt.

**The file appears but has one row.**

* **Cause:** BOOT was released immediately, so the take ended at once.
* **Solution:** press and hold during the dots, and release after ``samples`` is printed.

**``raw`` barely changes between ``still`` and ``wave``.**

* **Cause:** your hand was too far from the sensor, or the room is very bright.
* **Solution:** move the hand within 10 cm of the sensor while waving.

**The upload finishes, but the dataset stays empty.**

* **Cause:** the CSV Wizard was never finished, so the platform does not know what the columns are,
  or the sample length limit is longer than the recording.
* **Solution:** run the CSV Wizard on one recording first, and set the limit to 3000 ms.

**Each sample arrived with a label like ``still_0001``.**

* **Cause:** the file name was uploaded with an underscore. The label runs to the first dot; the
  underscore is part of a label.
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

The takes are now a dataset on a training platform:

* a dataset is the recordings plus their labels; Edge Impulse takes the label from the file name
* the CSV Wizard map is written once and used by every later upload
* three seconds at 50 Hz is 150 rows, and that length is what a window will be next

Next the project gets an impulse: a window, a processing block and a learning block, chosen and
trained in the browser.
