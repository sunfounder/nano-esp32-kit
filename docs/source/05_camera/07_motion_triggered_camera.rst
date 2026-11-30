.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
09 Motion-Triggered Camera
==========================

*You will leave the board watching a doorway, and it will save a photo by itself when someone
walks past.*

**What is new here.** Nine lessons of this chapter read the camera; this one reads a **sensor**
and lets the sensor decide when the camera matters. That is the shape of every real camera
trap: idle, detect, capture.

In this lesson, you will build:

* a motion sensor on ``D2`` and a camera on the same board
* a photo taken only when motion starts, not while it continues
* a header that tells you what the board is doing right now

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.5 inch TFT panel that plugs into it
* a micro SD card, FAT32
* a PIR motion sensor

**Three steps to see it**

#. Install **Adafruit GFX Library** and **Adafruit ST7735 and ST7789 Library**.
#. PIR sensor: ``VCC`` to ``3V3``, ``GND`` to ``GND``, ``OUT`` to ``D2``.
#. Board: **Arduino Nano ESP32**, then switch the expansion board **off**, upload, switch it
   **on**, and press **RESET**.

You should see ``watching`` in the header. Wave a hand in front of the sensor and a file
appears on the card.

2. Code
-------

Open the sketch of this lesson,
``nanoesp32code/05_camera/07_motion_triggered_camera/07_motion_triggered_camera.ino``, and
upload it.

**One thing to notice.** Motion is an **edge**, not a level. A PIR stays high for seconds, so
the sketch compares with the previous reading and shoots once per event:

.. code:: cpp

   bool motion = digitalRead(PIR_PIN) == HIGH;
   if (motion && !lastMotion) { /* shoot once */ }
   lastMotion = motion;

.. note::

   **Going deeper — only if you are curious.** A PIR needs about 30 seconds to settle after
   power-up - that is why the sketch prints ``warming`` first. The cooldown between two photos
   is also a ``millis`` comparison, so two people walking past do not produce one blurry pair
   of photos a millisecond apart.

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
        - two files, not one: the edge comes back when the sensor falls
    *   - keep your hand moving in front of the sensor
        - only one photo: a held sensor is not a new event
    *   - cover the PIR sensor and walk past
        - nothing happens; the camera cannot see what the sensor misses
    *   - lower the cooldown
        - more photos per minute, and more chance of duplicates

**Then try a challenge.** Keep the last photo on the panel, so you can see the person who
triggered it. It is ``cameraShow`` once, after the save.

4. Troubleshooting
------------------

**Nothing is ever detected.**
 * *Cause:* the PIR is still warming up, or ``OUT`` is not on ``D2``.
 * *Solution:* wait 30 seconds after RESET, and check the header says ``watching``.

**A photo every few seconds with nobody there.**
 * *Cause:* the PIR sees heat from a radiator, a window or a moving curtain.
 * *Solution:* aim it away, and raise the cooldown.

**The sensor triggers but no file appears.**
 * *Cause:* the card is not mounted, so the shot is taken and dropped.
 * *Solution:* the header says ``no card``; the camera still works, the saving does not.

5. Summary
----------

You can now build a camera that decides for itself:

* a sensor can be the trigger; the camera only has to be ready
* motion is an edge - compare with the previous reading
* a cooldown in ``millis`` turns a stream of events into one photo each

That is the camera chapter: prove it, photograph, preview, save, browse, automate and send. The
next chapter uses these same pictures as data rather than as photographs.
