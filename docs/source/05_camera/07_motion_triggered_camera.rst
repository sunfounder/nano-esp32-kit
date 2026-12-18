.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
07 Motion-Triggered Camera
==========================

*You will leave the board watching a doorway, and it will save a photo by itself when someone
walks past.*

**What is new here.** Every lesson of this chapter so far read the camera; this one reads a
**sensor** and lets the sensor decide when the camera matters. That is the shape of every real
camera trap: idle, detect, capture.

In this lesson, you will build:

* a motion sensor on ``D0`` and a camera on the same board
* three photos per event, not one per frame
* Serial Monitor lines that tell you what the board is doing

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* a micro SD card, FAT32
* a PIR motion sensor

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from the Library Manager - it brings in
   **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg**.
#. PIR sensor: ``VCC`` to ``3V3``, ``GND`` to ``GND``, ``OUT`` to ``D0``.
#. Board: **Arduino Nano ESP32**, then switch the expansion board **off**, upload, switch it
   **on**, and press **RESET**.

You should see the waiting line in the Serial Monitor. Wave a hand in front of the sensor and
three files appear on the card.

2. Code
-------

Open the sketch of this lesson,
``05_camera/07_motion_triggered_camera/07_motion_triggered_camera.ino``, and
upload it.

**One thing to notice.** Motion is an **edge**, not a level. A PIR stays high for seconds, so
the sketch compares with the previous reading and shoots once per event:

.. code:: cpp

   bool motion = digitalRead(PIR_PIN) == HIGH;
   if (motion && !wasHigh && shotsLeft == 0 && now - lastEvent > COOLDOWN_MS) {
     shotsLeft = SHOTS_PER_EVENT;
     lastEvent = now;
     lastShot = 0;
   }
   wasHigh = motion;

.. note::

   **Going deeper — only if you are curious.** A PIR needs about a minute to settle after
   power-up - that is why the sketch prints its waiting line. The cooldown between two events
   is also a ``millis`` comparison, so one person standing in front of the sensor is one event
   with three photos, not three separate events.

.. literalinclude:: ../_code/05_camera/07_motion_triggered_camera/07_motion_triggered_camera.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - wave your hand, wait, wave again
        - six files, not three: the edge comes back when the sensor falls
    *   - keep your hand moving in front of the sensor
        - one event only: three photos, then the cooldown starts
    *   - cover the PIR sensor and walk past
        - nothing happens; the camera cannot see what the sensor misses
    *   - lower the cooldown
        - more events per minute, and more chance of duplicates

**Then try a challenge.** Add the TFT panel and keep the last photo on it: ``ext.display.begin(1)``
in setup, and after a save read the newest file and draw it with ``ext.display.drawJpegFit``.

4. Troubleshooting
------------------

**Nothing is ever detected.**
 * *Cause:* the PIR is still warming up, or ``OUT`` is not on ``D0``.
 * *Solution:* wait a minute after RESET, and check the Serial Monitor shows the waiting line.

**A photo every few seconds with nobody there.**
 * *Cause:* the PIR sees heat from a radiator, a window or a moving curtain.
 * *Solution:* aim it away, and raise the cooldown.

**The sensor triggers but no file appears.**
 * *Cause:* the card is not mounted, so the shot is taken and dropped.
 * *Solution:* the Serial Monitor says ``no card - photos cannot be saved``; the camera still
   works, the saving does not.

5. Summary
----------

You can now build a camera that decides for itself:

* a sensor can be the trigger; the camera only has to be ready
* motion is an edge - compare with the previous reading
* a burst and a cooldown in ``millis`` turn a stream of events into one set of photos each

That is the camera chapter: prove it, photograph, preview, save, browse, automate and send. The
next chapter uses these same pictures as data rather than as photographs.
