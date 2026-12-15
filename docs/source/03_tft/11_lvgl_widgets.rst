.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _lvgl_widgets:

11 LVGL Widgets
===============

*You will build a control panel of ready-made widgets that runs real parts: the light sensor
feeds the chart, the slider sets an LED's brightness, and the switch turns that LED on and off.*

**What is new here.** Every screen so far was a list of drawing calls the sketch ran in order. A
**UI toolkit** turns that around: you declare what should be on the screen, and the library
decides which pixels to touch and when.

**LVGL** (the Light and Versatile Graphics Library) is that toolkit. It is an
open-source library written for small displays on microcontrollers, and it brings the three
things the previous lessons built by hand: the widgets themselves (a label, a slider, a switch, a
bar, a chart), the layout that places them, and the event loop that notices a value changed.

**Why use it.** Drawing every frame by hand was the point of the last ten lessons: it is how a
frame, a clip and a flush stop being magic. A real interface is a settings page or a menu that
carries a slider, a switch and a chart at once - hundreds of those calls, repeated for every
state a control can be in. LVGL carries them. The sketch says the slider is at 40 percent, and
the library repaints only the strip that changed. One widget knows how a slider looks, how it
moves when its value changes, and how to keep the rest of the screen untouched.

**It is also a second library.** LVGL is not part of the panel setup the other lessons use, so it
has to be installed from the Library Manager before this sketch will build. That makes this the
one page in the chapter whose Setup is not the same as the last one, and its warning box is the
one to read before the code.

In this lesson, you will build:

* create five LVGL widgets and place them with align calls rather than coordinates
* hand LVGL's finished rectangles to the panel through one flush callback
* bind a widget to a pin with its own event callback
* let ``lv_timer_handler()`` run the screens, the animations and the events from ``loop()``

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
    *   - :ref:`cpn_breadboard`
        - \-
    *   - :ref:`cpn_wires`
        - \-
    *   - :ref:`cpn_led`
        - \-
    *   - :ref:`cpn_resistor`
        - \-
    *   - :ref:`cpn_phototransistor`
        - \-

Two resistors: **220 ohm** in series with the LED, and **5.1 kohm** for the light sensor. Both
circuits are ones the reader has built: the LED is the first blinking project's, and the
phototransistor on ``A2`` is the one the chart lesson used.

**Software Requirements - this lesson needs one library the others did not**

.. warning::

    Without **lvgl** installed, this sketch stops at ``lvgl.h: No such file or directory``
    before a single line of it runs. No wire and no edit to the sketch can fix that: the header
    is simply not on the machine yet.

    **Tools > Manage Libraries**, search for ``lvgl``, and install **lvgl** (9.x).

Install **SunFounder Nano ESP32 Extension** as the previous lessons did - it brings the panel
up - and nothing else is needed. :doc:`/get_start/first_run` covers the board package and the
pin numbering.

.. note::

    **The first upload takes a couple of minutes.** That is LVGL being compiled, once; the IDE
    keeps the result. Every later upload of this sketch takes seconds, and editing the sketch
    does not throw the cache away.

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

**Wiring**

The LED is the slider's load, and the phototransistor is the chart's source:

.. list-table::
    :widths: 26 26 48
    :header-rows: 1

    *   - From
        - To
        - Note
    *   - ``D2``
        - 220 ohm resistor, then LED **anode**
        - the sketch fades this pin with ``analogWrite``
    *   - LED **cathode**
        - a ``GND`` socket
        - the short leg
    *   - ``3V3``
        - phototransistor, **short** leg
        - the collector
    *   - phototransistor, **long** leg
        - ``A2`` **and** the 5.1 kohm resistor
        - the emitter; all three in the same row
    *   - other leg of the resistor
        - a ``GND`` socket
        - turns the light-driven current into a voltage

.. image:: /img/wiring/wiring_cloud_dashboard.png
    :width: 100%
    :align: center
    :alt: Breadboard with a phototransistor on A2 through its 5.1 kohm resistor to GND, and a red LED on D2 with its 220 ohm resistor

**The BOOT button**

**BOOT** is the input: a short press steps the slider, a long press flips the switch. The button is
beside the USB socket and the sketch reads it as ``SNE_BUTTON_BOOT`` with the chip's pull-up on,
so it reads ``LOW`` while it is pressed.

2. Code
-------

#. Open the sketch: **File > Open**, then ``03_tft/11_lvgl_widgets/11_lvgl_widgets.ino`` in the code
   you downloaded.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**, then press **BOOT** once and hold it.

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, panel in landscape,
                           D2 as an output, A2 as an input, LVGL started,
                           a 320 x 60 draw buffer in PSRAM, a display created with its flush callback,
                           five widgets built, the BOOT button read with a pull-up
   loop      ->  read BOOT: a tap steps the slider, a long press flips the switch
             ->  lv_timer_handler(): the events, the animations and the chart's 400 ms timer
             ->  wait 5 ms

**Expected result**

.. code-block:: text

   LVGL Widgets
   widgets ready
   slider 20
   switch on
   slider 40

The panel shows a dark blue background with a label at the top reading ``Light 52 %   slider 0``, a
slider top right, a switch on the left, a bar below the slider, and a cyan line chart across the
bottom that gains one light reading every 400 ms. Cover the sensor and
the label falls, the bar shortens and the line drops; tap **BOOT** and the slider moves by 20 and the
LED gets brighter once the switch is on. Hold **BOOT** and the switch flips, which is what turns
the LED on and off at all. The percentages belong to your room, so the numbers above are
illustrative.

.. figure:: img/lvgl_widgets.png
    :width: 100%
    :align: center

    The five widgets, laid out as the sketch's align calls put them. The label, the bar and the chart
    carry the light reading; the slider carries the LED's duty.

.. literalinclude:: ../_code/03_tft/11_lvgl_widgets/11_lvgl_widgets.ino
   :language: cpp
   :linenos:

**How the sketch is built.** The listing above is the whole file. The paragraphs below take it
apart: the bridge to the panel, the widgets, the events, the memory, the timers and the button.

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

**A widget reaches the hardware through its event.** A widget that changes sends an event, and one
callback registered with ``lv_obj_add_event_cb`` is what turns that change into a pin. The slider's
callback writes the value to the LED as a PWM duty, and stops if the switch is off:

.. code-block:: cpp

   void onSlider(lv_event_t *e) {
     applyLed();
   }
   // applyLed(): analogWrite(LED_PIN, on ? v * 255 / 100 : 0);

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
the end of ``loop()``. The chart's own timer is created inside LVGL and fires from that same call;
its callback reads the sensor and rewrites the label:

.. code-block:: cpp

   lv_timer_create(onChartTick, 400, nullptr);
   // in loop():
   lv_timer_handler();

**BOOT is one button with two meanings.** The sketch keeps the previous reading and the moment of
the press, so a tap (under 600 ms) steps the slider and a long press flips the switch. Holding the
button does not repeat, because the action runs when the button is released:

.. code-block:: cpp

   if (pressed && !last) downAt = millis();
   if (!pressed && last) {
     if (millis() - downAt > 600) toggleSwitch();   // a long press flips the switch
     else                         stepSlider();     // a tap steps the slider
   }

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the widgets are controlled by numbers and
the LED is controlled by the two callbacks:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``if (millis() - downAt > 600)`` → ``> 100``
        - a normal press now flips the switch instead of stepping the slider, and one gesture does both
    *   - ``lv_slider_set_value(slider, v, LV_ANIM_ON)`` in ``stepSlider`` → ``LV_ANIM_OFF``
        - the slider jumps to the new value and the LED changes at once, instead of sliding there
    *   - ``v + 20`` in ``stepSlider`` → ``v + 5``
        - five presses to reach full brightness, and the LED steps are smaller
    *   - ``analogWrite(LED_PIN, ...)`` in ``applyLed`` → ``digitalWrite(LED_PIN, on ? HIGH : LOW)``
        - the LED becomes on or off with nothing in between: the slider no longer sets brightness
    *   - ``LV_BUF_LINES`` ``60`` → ``10``
        - the same picture in smaller strips: more flushes, and a fraction of the memory
    *   - ``lv_timer_create(onChartTick, 400, nullptr)`` → ``100``
        - the chart fills four times faster and the label follows the light more closely

**Try it yourself.** No upload needed. Cover the sensor and watch the label, the bar and the chart:
all three come from the same ``lightPercent()`` call, which is why they always agree. Then press
**BOOT** while the switch is off: the slider moves and the LED stays dark - the LED is the switch's
business, not the slider's.

**Further exercise.** Move the LED's duty to a different rule: make the switch select *direction*
and let the light sensor set the brightness, so a dark room dims the LED and a bright one raises it.
Only ``applyLed()`` changes - the widgets and the chart stay as they are.

4. Troubleshooting
------------------

**The LED never lights, but the slider moves.**

* **Cause:** the switch is off, or the LED is the wrong way round.
* **Solution:** a long press on **BOOT** flips the switch; the LED's flat side and its short leg go
  to ``GND``.

**The slider moves and the LED stays at full brightness.**

* **Cause:** ``applyLed`` was changed to ``digitalWrite``, or the switch's state is checked in one
  place and not the other.
* **Solution:** keep one ``applyLed()`` for both callbacks: on is ``v * 255 / 100``, off is 0.

**``LVGL buffer alloc failed`` appears on the monitor.**

* **Cause:** ``ps_malloc`` returned null, so PSRAM was not available or the size was too large.
* **Solution:** lower ``LV_BUF_LINES``; 60 lines needs about 38 KB, and 10 lines is enough to prove
  the display works.

**The screen stays black and the monitor says ``widgets ready``.**

* **Cause:** the flush callback is not reaching the panel, or the colour format is not RGB565.
* **Solution:** check that ``lv_display_set_flush_cb(disp, flushScreen)`` is called and that
  ``lv_conf.h`` leaves the colour format at RGB565; then press **RESET**.

**``lvgl.h: No such file or directory`` appears in the build output.**

* **Cause:** the **lvgl** library is not installed, or the IDE was already open when it was.
* **Solution:** install it from the Library Manager, close and reopen the IDE so it rescans its
  libraries, then upload again.

**``lv_conf.h: No such file or directory`` appears in the build output.**

* **Cause:** the build did not apply ``build_opt.h`` - an Arduino IDE older than 2.2
  ignores that file, and LVGL then insists on its configuration file.
* **Solution:** update the IDE. To stay on the old one, copy ``lv_conf_template.h`` out of the
  ``lvgl`` folder into the ``libraries`` folder as ``lv_conf.h``, change its first
  ``#if 0`` to ``#if 1``, and upload again.

**The chart stays flat at 0 or at 100.**

* **Cause:** the phototransistor's legs are swapped, so the divider sits at a rail.
* **Solution:** the **short** leg is the collector and goes to ``3V3``; the long leg shares the row
  with ``A2`` and the 5.1 kohm resistor.

**BOOT does nothing.**

* **Cause:** the wrong button, or the press is too short for ``millis()`` to see it between passes.
* **Solution:** hold it for a moment; a tap has to last a few milliseconds at least.

5. Summary
----------

You have built a screen out of objects instead of drawing calls, and wired it to two pins:

* a widget is created once, then moved and updated by value
* a widget that changes sends an event, and the callback is where the hardware is touched
* the toolkit needs a buffer, a clock and a moment in ``loop()``
* one flush callback is the entire link between a GUI library and this panel
* alignment replaces the coordinate arithmetic of the previous lessons

That ends the screen. You have drawn it, written on it, measured it, charted it, played on it,
assembled it from widgets, and driven two real parts from it; the next chapter takes the same board
onto the network.
