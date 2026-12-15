.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _lvgl_widgets:

11 LVGL Widgets
===============

*You will build a control panel out of ready-made widgets - a label, a button, a slider, a
switch, a bar and a chart - and change it by setting values instead of drawing pixels.*

**What is new here.** Every screen so far was a list of drawing calls the sketch ran in order. A
UI toolkit turns that around: you declare what should be on the screen, and the library decides
which pixels to touch and when. One widget already knows how a slider looks, how it moves under
a finger, and how to repaint only the strip of screen it covers.

In this lesson, you will build:

* create six LVGL widgets and place them with align calls rather than coordinates
* hand LVGL's finished rectangles to the panel through one flush callback
* let ``lv_timer_handler()`` run the screens and the events from ``loop()``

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
    *   - the 2.4-inch TFT panel, already mounted on that board
        - \-

The **BOOT** button is the Nano's own, so there is nothing to place: no breadboard, no button, no
jumper wire. This is the only lesson in the chapter that needs no part at all.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** and **lvgl** (9.x) from **Tools > Manage Libraries**.
The first brings the panel up and the second is the widget toolkit; nothing else is needed.

LVGL wants one configuration file before it compiles:

#. In the lvgl library folder, copy ``lv_conf_template.h`` to ``lv_conf.h``.
#. Open ``lv_conf.h`` and change its **first** ``#if 0`` to ``#if 1``; everything below that line
   is then read.
#. Keep ``LV_COLOR_DEPTH 16``. The panel speaks 16-bit colour, and a different depth is the
   fastest way to a screen that is black or full of garbage.

:doc:`/get_start/first_run` covers the board package and the pin numbering; the rest of the
one-time setup is the same as the previous ten lessons.

**Pins the panel occupies**

The panel is part of the expansion board, so nothing is wired to it. It keeps these four pins, which
are therefore not available to anything else in this chapter:

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - Silkscreen
        - Arduino pin
        - Role
    *   - ``D13``
        - 13
        - chip select
    *   - ``A0``
        - 17
        - data / command
    *   - ``A1``
        - 18
        - SPI clock
    *   - ``B0``
        - 14
        - SPI data out

**The BOOT button**

No wiring either: the button is beside the USB socket and the sketch reads it as ``SNE_BUTTON_BOOT``
with the chip's pull-up on, so it reads ``LOW`` while it is pressed.

2. Code
-------

#. Open the sketch: **File > Open**, then ``03_tft/11_lvgl_widgets/11_lvgl_widgets.ino`` in the code
   you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**, then press **BOOT**.

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           LVGL started, a 320 x 60 draw buffer in PSRAM,
                           a display created and its flush callback set,
                           six widgets built, the BOOT button read with a pull-up
   loop      ->  read BOOT; a new press updates the label, the slider, the bar and the switch
             ->  lv_timer_handler(): run the timers, the animations and the redraws
             ->  wait 5 ms

**One callback is the whole bridge.** LVGL never touches the panel. It paints into the buffer and
calls this function for every finished rectangle; the sketch hands that rectangle to
``ext.display`` — the same object the previous lessons drew on — and tells LVGL it may reuse the
buffer:

.. code-block:: cpp

   void flushScreen(lv_display_t *disp, const lv_area_t *area, uint8_t *pixels) {
     const int w = area->x2 - area->x1 + 1;
     const int h = area->y2 - area->y1 + 1;
     ext.display.drawRgb565(reinterpret_cast<const uint16_t *>(pixels), w, h, area->x1, area->y1);
     lv_display_flush_ready(disp);
   }

**Widgets are objects, not drawing calls.** A label or a slider is created once, given a parent and
an alignment, and kept in a pointer. Nothing draws it at that moment: the object exists, and the
library draws it on the next refresh. That is why moving the highlight in the menu lesson took
careful repainting, and moving a slider here takes one call:

.. code-block:: cpp

   lv_slider_set_value(slider, v, LV_ANIM_ON);
   lv_bar_set_value(bar, v, LV_ANIM_ON);

**The draw buffer is a strip, not a frame.** Six hundred and forty pixels wide by sixty high, of
what goes on the panel: 38 KB, taken from PSRAM rather than from the sketch's own RAM. LVGL fills
that strip with the part it is painting and flushes it, and only then starts the next one, which
is what keeps a 150 KB frame out of the ESP32's memory:

.. code-block:: cpp

   const size_t px = ext.display.width() * LV_BUF_LINES;
   lvBuf = (uint8_t *)ps_malloc(px * 2);
   lv_display_set_buffers(disp, lvBuf, nullptr, px * 2, LV_DISPLAY_RENDER_MODE_PARTIAL);

**Nothing moves until the timer runs.** LVGL has no thread of its own, so it needs two things from
the sketch: a clock, which is ``millis()``, and a chance to run, which is ``lv_timer_handler()`` at
the end of ``loop()``. The chart's own timer is created inside LVGL and fires from that same call,
not from the sketch's loop:

.. code-block:: cpp

   lv_timer_create(onChartTick, 400, nullptr);
   // in loop():
   lv_timer_handler();

**BOOT is read the same way as any button.** The sketch keeps the previous reading and acts only
when it changed, so holding the button counts one press, not a hundred:

.. code-block:: cpp

   static bool last = true;
   bool pressed = (digitalRead(SNE_BUTTON_BOOT) == LOW);
   if (pressed && !last) onBoot();
   last = pressed;

.. literalinclude:: ../_code/03_tft/11_lvgl_widgets/11_lvgl_widgets.ino
   :language: cpp
   :linenos:

**Expected result**

.. code-block:: text

   LVGL Widgets
   widgets ready
   BOOT pressed: 1
   BOOT pressed: 2

The panel shows a dark blue background with a label at the top reading ``BOOT pressed: 0``, a
``Button`` top left, a slider top right, a switch below the button, a bar below the slider, and a
cyan line chart across the bottom that gains a point every 400 ms. Each press of **BOOT** counts up
in the label, moves the slider and the bar by five, and flips the switch. The chart's values are
random, so your line will not match the picture.

.. figure:: img/lvgl_widgets.png
    :width: 100%
    :align: center

    The six widgets, laid out as the sketch's align calls put them, after two presses of BOOT.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the layout is controlled by the numbers,
not by coordinates:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``lv_label_set_text(label, "BOOT pressed: 0")`` → ``"Hello"``
        - the text at the top changes, and the first press replaces it again: the label is redrawn, not drawn twice
    *   - ``LV_ALIGN_TOP_MID`` on the label → ``LV_ALIGN_BOTTOM_MID``
        - the label moves to the bottom edge and sits on top of the chart
    *   - ``LV_BUF_LINES`` ``60`` → ``10``
        - the same picture in smaller strips: more flushes, and a fraction of the memory
    *   - ``lv_slider_set_value(slider, v, LV_ANIM_ON)`` → ``LV_ANIM_OFF``
        - the slider jumps to the new value instead of sliding there, and the bar follows at once
    *   - ``lv_chart_set_point_count(chart, 24)`` → ``6``
        - a much coarser line: the same history drawn with four times fewer points
    *   - ``lv_timer_create(onChartTick, 400, nullptr)`` → ``100``
        - the chart fills four times faster and the redraws start to be visible at the edges

**Try it yourself.** No upload needed. Press **BOOT** and hold it: the label counts once, because
the sketch acts on a change, not on the level. Let go and press again for the next count. Then
watch the slider while it animates: you can press again in the middle, and the new target is taken
from where the slider is at that moment, not from where it was asked to go.

**Further exercise.** Add a seventh widget of your own - a second label that shows the slider's
value, updated in ``onBoot`` with ``lv_label_set_text_fmt``. Then delete the chart and watch the
bottom of the screen stay black: the widgets that are gone are no longer redrawn, and nothing else
clears the area they used.

4. Troubleshooting
------------------

**``LVGL buffer alloc failed`` appears on the monitor.**

* **Cause:** ``ps_malloc`` returned null, so PSRAM was not available or the size was too large.
* **Solution:** lower ``LV_BUF_LINES``; 60 lines needs about 38 KB, and 10 lines is enough to prove
  the display works.

**The screen stays black and the monitor says ``widgets ready``.**

* **Cause:** the flush callback is not reaching the panel, or the colour format is not RGB565.
* **Solution:** check that ``lv_display_set_flush_cb(disp, flushScreen)`` is called and that
  ``lv_conf.h`` has ``LV_COLOR_DEPTH 16``; then press **RESET**.

**The screen is full of stripes or wrong colours.**

* **Cause:** ``LV_COLOR_DEPTH`` is not 16, so LVGL writes a pixel size the panel cannot read.
* **Solution:** set ``LV_COLOR_DEPTH 16`` in ``lv_conf.h`` and upload again.

**The widgets appear once and then never move.**

* **Cause:** ``lv_timer_handler()`` is not being called, so LVGL never gets a chance to refresh.
* **Solution:** keep the call in ``loop()``, and do not put a long ``delay()`` in front of it.

**BOOT counts several times per press.**

* **Cause:** the edge check was removed, so the pressed level is acted on in every pass.
* **Solution:** keep the ``last`` comparison around the ``onBoot()`` call.

5. Summary
----------

You have built a screen out of objects instead of drawing calls:

* a widget is created once, then moved and updated by value
* the toolkit needs a buffer, a clock and a moment in ``loop()``
* one flush callback is the entire link between a GUI library and this panel
* alignment replaces the coordinate arithmetic of the previous lessons

That ends the screen. You have drawn it, written on it, measured it, charted it, played on it, and
now assembled it from widgets; the next chapter takes the same board onto the network.
