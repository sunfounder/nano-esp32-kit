.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _motion_triggered_camera:

07 Motion-Triggered Camera
==========================

*You will leave the board watching a doorway, and it will save a photo by itself when someone
walks past.*

**What is new here.** Every lesson of this chapter so far took its pictures on command - a press of
a button, a timer, a request from a browser. This one hands the decision to a **sensor**: a PIR
(passive infrared) module on ``D0`` goes HIGH when it sees movement, and the camera takes three
photos. That is the shape of every camera trap: idle, detect, capture, cool down.

**The panel is not used in this lesson.** The sketch never starts the display, so the Serial
Monitor and the card are the output; the panel may keep the last picture it showed. The camera is
no longer the trigger: it only has to be ready when the sensor calls.

In this lesson, you will build:

* wire a PIR sensor to ``D0`` and read it as one digital input
* let one rising edge start a burst of three photos, not one per frame
* add a cool-down so one visitor is one event, and print every step in the Serial Monitor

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
    *   - the camera module, already fitted to that board
        - \-
    *   - a microSD card, FAT32, in the card slot
        - \-
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_pir`
        - \-

Three jumper wires, one for each pin of the PIR module. The shutter is the sensor; no button is
used.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings
**Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg** with it, so
there is nothing else to fetch: the library drives the camera and the card. No library is needed
for the PIR; its output is one digital pin. The board package and the pin-numbering setting are on
:doc:`/get_start/first_run`; :doc:`/get_start/libraries` lists every library the course uses.

**Wiring**

The PIR module has three pins - supply, ground and output - and its output goes to ``D0``:

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``3V3``
        - PIR ``VCC``
        - the module runs from 3.3 V
    *   - a ``GND`` socket
        - PIR ``GND``
        - shared ground
    *   - ``D0``
        - PIR ``OUT``
        - ``HIGH`` while the module sees movement

The camera, the panel and the card slot sit on the expansion board and keep their own pins; ``D0``
and ``D1`` are the two pins they leave free, so the sensor has room. :doc:`/expansion_board` lists
the whole pin map.

.. image:: /img/wiring/wiring_motion_triggered.png
    :width: 100%
    :align: center
    :alt: PIR module on the breadboard with VCC and GND on the rails and OUT on D0

.. note::

   The module's two trimmers set how far it sees and how long it stays HIGH, and its jumper chooses
   the trigger mode; :ref:`the PIR module page <cpn_pir>` explains them. The sketch triggers once per
   rising edge, so the module's delay changes how long its output stays HIGH, not how many photos a
   burst takes.

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``05_camera/07_motion_triggered_camera/07_motion_triggered_camera.ino`` in the code you
   downloaded.
#. Wire the PIR as the table shows, with OUT on ``D0``.
#. Insert a FAT32 microSD card, then switch the expansion board **off**, upload, switch it **on**
   again, and press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Wait about a minute for the sensor to settle, then wave a hand in front of it.

**Expected result**

.. code-block:: text

   Motion-Triggered Camera
   waiting for movement (the PIR needs about a minute to settle)
   movement - taking three photos
   /sdcard/motion_0001.jpg  84210 bytes
   /sdcard/motion_0002.jpg  85673 bytes
   /sdcard/motion_0003.jpg  84991 bytes
   event done, next one in 30 s

The first two lines come from ``setup()`` about three seconds after RESET. Wave a hand in front of
the sensor after the warm-up: the movement line appears, then one file line per photo, about 1.5
seconds apart, then the event-done line. The byte counts belong to the scene, so the numbers above
are illustrative; the names and the counter are not. A later event continues the numbering with
``motion_0004.jpg`` and so on.

The sketch does not draw on the panel and does not use a button. A card that is missing at
start-up prints ``no card - photos cannot be saved`` right after the title, and the waiting line
still follows; each event then prints that same line once per attempted photo and writes no file.

.. literalinclude:: ../_code/05_camera/07_motion_triggered_camera/07_motion_triggered_camera.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           D0 an input, card mount (a line if it fails), camera start
                           (two lines if it fails), print the warm-up line
   loop      ->  now = millis(), read D0
             ->  rising edge, no burst running, cool-down passed?
                     "movement - taking three photos", queue three shots,
                     remember the event
             ->  a shot is due? (the first at once, then 1.5 s apart)
                     card mounted? save /sdcard/motion_NNNN.jpg; number += 1 on success
                     last shot: "event done, next one in 30 s"
             ->  remember this reading, wait 20 ms

**The sensor is digital, and motion is an edge.** A PIR has already made the decision: its output is
HIGH while it sees movement, and it stays HIGH for seconds. The sketch therefore looks for the
change from LOW to HIGH:

.. code-block:: cpp

   static bool wasHigh = false;
   bool motion = digitalRead(PIR_PIN) == HIGH;
   if (motion && !wasHigh && shotsLeft == 0 && now - lastEvent > COOLDOWN_MS) {
     Serial.println("movement - taking three photos");
     shotsLeft = SHOTS_PER_EVENT;
     lastEvent = now;
     lastShot = 0;
   }
   wasHigh = motion;

``wasHigh`` is the previous reading, so a movement that keeps the sensor HIGH is still one event.
The other two conditions keep a burst from starting twice: ``shotsLeft == 0`` means no burst is
running, and ``now - lastEvent > COOLDOWN_MS`` is the gap since the last event. ``lastEvent`` starts
at 0, so the first thirty seconds after RESET are a cool-down as well, and the sensor itself needs
about a minute to settle; together that is why the monitor asks you to wait.

**One event is a burst of three, made by a counter and a timer.** The burst is a countdown, not
three nested ``delay`` calls:

.. code-block:: cpp

   if (shotsLeft > 0 && (lastShot == 0 || now - lastShot >= GAP_MS)) {
     lastShot = now;
     takeOne();
     shotsLeft--;
     if (shotsLeft == 0) {
       Serial.printf("event done, next one in %lu s\n", COOLDOWN_MS / 1000);
     }
   }

``shotsLeft`` is the number of photos still owed to this event. The first one is taken at once
because ``lastShot`` is set to 0 when the event starts; the next two wait for ``GAP_MS``, 1.5
seconds. Nothing in this loop waits for a whole interval, so the sensor is read on every pass even
while a burst is running. The line ``event done, next one in 30 s`` prints when the counter reaches
0. The cool-down itself runs from ``lastEvent``, which was set at the first detection, so the next
event can start about thirty seconds after the first movement - a little under thirty seconds after
that line.

**A shot is a fresh still written to the card.** The burst only decides *when*; each shot is the
same kind of photo as before:

.. code-block:: cpp

   void takeOne() {
     if (!ext.sd.mounted()) {
       Serial.println("no card - photos cannot be saved");
       return;
     }
     char path[48];
     snprintf(path, sizeof(path), "/sdcard/motion_%04u.jpg", photoNumber);
     if (saveJpeg(path)) {
       photoNumber++;
     }
   }

``photoNumber`` is the next file number; it advances only after a successful write. ``saveJpeg``
captures, encodes at JPEG quality 85, writes the bytes and frees them, exactly as in the pocket
camera and the time-lapse lessons. A missing card is checked here too: the sketch prints
``no card - photos cannot be saved`` and returns without a photo, and the countdown still finishes.
A RESET starts ``photoNumber`` at 1 again, so the first file of the new run overwrites
``motion_0001.jpg``.

**Mount the card before the camera.** The setup order matters on this board, but neither failure
stops the sketch:

.. code-block:: cpp

   if (!ext.sd.begin()) {
     Serial.println("no card - photos cannot be saved");
   }
   if (!ext.camera.begin()) {
     Serial.printf("camera init failed: %d\n", ext.camera.lastError());
     Serial.println("no camera - nothing to capture");
   }
   Serial.println("waiting for movement (the PIR needs about a minute to settle)");

The card has to be mounted before the camera starts; the other order makes the mount fail. The
sketch keeps running after either message: with no card, each shot reports the missing card; with
no camera, a trigger still prints the movement line and the event line, but every capture returns
nothing and no file is written. The warm-up line is printed in both cases, so read the lines above
it.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the Serial Monitor and the card are the
output:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - wait a minute, wave, wait, wave again after the cool-down
        - two events: ``motion_0001``-``0003``, then ``0004``-``0006``
    *   - keep your hand moving in front of the sensor for ten seconds
        - still one event, three photos: the sensor stays HIGH, so there is only one rising edge
    *   - wave, wait five seconds, wave again
        - still one event: the second rising edge is inside the thirty-second cool-down
    *   - ``SHOTS_PER_EVENT`` ``3`` → ``1``
        - one photo per event; the monitor still prints ``movement - taking three photos``, because
          that line is a fixed string and not built from the constant
    *   - ``GAP_MS`` ``1500`` → ``200``
        - the three photos arrive almost together; the last two are likely the same scene
    *   - ``COOLDOWN_MS`` ``30000`` → ``5000``
        - the next event can start five seconds after the first detection, and the printed line
          says ``next one in 5 s``
    *   - ``PIR_PIN`` ``D0`` → ``D1`` in the sketch only
        - nothing ever triggers: the sensor is still wired to D0
    *   - take the card out and press RESET
        - ``no card - photos cannot be saved`` appears at start-up; each event prints it once per
          attempted photo and no file appears
    *   - cover the PIR and walk past
        - nothing happens: the sensor is the trigger, and the camera cannot see what it misses

**Try it yourself.** No upload needed. With the room still, watch the monitor for a minute: no line
appears until something in the sensor's view moves. A PIR reacts to changes in infrared, not to a
warm room; that is why a person standing perfectly still can stop triggering it. Then slip a paper
tube over the dome and point it at a doorway: the sensor sees one narrow patch, and every trigger is
one you can cause with your own hand.

**Further exercise.** Add the panel: call ``ext.display.begin(1)`` in ``setup()``, and after an event
read the newest file from the card and draw it with ``ext.display.drawJpegFit``. The image then
appears as it is taken; the album lesson already shows the read-decode-fit sequence to copy.

4. Troubleshooting
------------------

**The board never reports movement.**

* **Cause:** ``OUT`` is on a pin other than ``D0``, the module has not finished its one-minute
  warm-up, or the first thirty seconds after RESET are still the starting cool-down.
* **Solution:** check that the monitor prints the waiting line, wait a minute, and check the wire to
  ``D0``. Print ``digitalRead(PIR_PIN)`` and wave: if the number never changes, the problem is the
  wiring or the module's setting, not the sketch.

**``no card - photos cannot be saved`` appears.**

* **Cause:** no card in the slot, the card is not FAT32, or the expansion board is switched off -
  the card is unpowered then.
* **Solution:** insert a FAT32 card label up, switch the board on, and press RESET. The movement
  lines still print without a card; only the files are lost.

**``camera init failed: 261`` appears.**

* **Cause:** no camera answered - the expansion board is switched off, or the camera ribbon is not
  seated. The next line, ``no camera - nothing to capture``, is the same failure in words. The
  sensor part still runs, so a trigger prints the movement line but no photo line follows.
* **Solution:** switch the board on and press RESET. If the line stays, switch off, reseat the
  ribbon with the gold contacts facing down, then switch on and press RESET. ``261`` is
  ``ESP_ERR_NOT_FOUND``, the camera's own "no SCCB ACK".

**Photos appear with nobody there.**

* **Cause:** the PIR sees something moving that is not a person - a radiator, sunlight through a
  window, a curtain, warm air from a vent - or the module was moved while it was settling.
* **Solution:** aim it away from those, turn the distance trimmer down, and use a paper tube to
  narrow its view. A longer ``COOLDOWN_MS`` turns a burst of false events into fewer events; it does
  not remove the source.

**The monitor prints ``event done, next one in 30 s`` and a wave five seconds later is ignored.**

* **Cause:** the cool-down starts at the first detection, not at the line; the three photos took
  about three seconds of that window. The next event is accepted thirty seconds after the
  movement, not thirty seconds after the line.
* **Solution:** wait for the window, or lower ``COOLDOWN_MS``. The number in the printed line is the
  whole window, not the time left.

**The same file name is overwritten after a RESET.**

* **Cause:** ``photoNumber`` starts at 1 in every run.
* **Solution:** change the ``motion_`` prefix for a new run, or delete the old files before
  starting.

5. Summary
----------

You can now build a camera that decides for itself:

* a PIR sensor is a digital input: HIGH while it sees movement, so the sketch looks for the rising
  edge and one visitor is one event
* a burst is a counter and a non-blocking timer; the cool-down runs from the first detection
* the sensor and the camera are separate: a missing card costs the files, not the detection
* the countdown and the file count are both reset by a RESET, so the first of a new run is
  ``motion_0001.jpg``

That is the camera chapter: prove it, preview it, capture stills and time-lapses, browse them,
stream them, and now automate them. The next chapter uses these same pictures as data for a model
rather than as photographs.
