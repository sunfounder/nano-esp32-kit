.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _internet_clock:

03 Internet Clock
=================

*You will make the board keep the correct date and time - ticking once a second, on a board that
has no clock of its own - and read it on the Serial Monitor.*

**What is new here.** A board without a battery has no idea what time it is after a power cut. The
network does: an NTP server answers "what time is it" once, and the board counts on its own from
there. This lesson is that one question and the count that follows.

In this lesson, you will build:

* set the time zone in seconds and watch the printed hour move
* ask an NTP server for the time, and recognise the "not yet" state before an answer
* keep the clock running while the Serial Monitor shows one line per second

1. Setup
--------

**What You Need**

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32
        - \-
    *   - Nano ESP32 Expansion Board
        - \-

**Software Requirements**

Nothing to install: the Wi-Fi stack and the time functions ship with the board package. No account
and no key are involved in this lesson.

**Wiring**

No wiring. The board needs a 2.4 GHz network with internet access, and the same credentials as the
previous lesson.

2. Code
-------

#. Open the sketch: **File > Open**, then ``04_iot/03_internet_clock/03_internet_clock.ino`` in
   the code you downloaded.
#. Edit ``WIFI_SSID``, ``WIFI_PASSWORD`` and, if needed, ``GMT_OFFSET`` at the top.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.

**Expected result**

.. code-block:: text

   Internet Clock
   connecting to your-network .......
   connected, IP 192.168.1.23
   waiting for the time server ...
   the time has not arrived yet
   the time has not arrived yet
   2024-05-02 14:03:07
   2024-05-02 14:03:08
   2024-05-02 14:03:09

The "not arrived yet" lines are the few seconds between joining the network and the server's
answer; then one line appears per second, and the last field counts up by one. The date and the
hour belong to the moment you run it, so the lines above are illustrative.

.. literalinclude:: ../_code/04_iot/03_internet_clock/03_internet_clock.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           join the network (dots, 15 s timeout, the IP or the failure line),
                           configTime(offset, dst, server), print "waiting for the time server ..."
   loop      ->  link lost? reconnect, ask the time server again
             ->  the clock still reads 1970? print "the time has not arrived yet", wait 1 s
             ->  once a second: fill a date structure, format it, print the line

**Asking once is enough.** ``configTime()`` tells the time library which server to use and which
offset to apply. From then on the board counts with its own timer, so an NTP request every second
would be wasteful and rude:

.. code-block:: cpp

   configTime(GMT_OFFSET, DST_OFFSET, NTP_SERVER);

**The time zone is a number, not a guess.** ``GMT_OFFSET`` is in seconds, so UTC+8 is ``8 * 3600``
and UTC-5 is ``-5 * 3600``. The second value is the daylight saving offset, and it stays ``0`` in
regions that do not use one. Getting this wrong is the most common reason a clock is "off by hours
but otherwise correct":

.. code-block:: cpp

   const long GMT_OFFSET = 8 * 3600;
   const int  DST_OFFSET = 0;

**Before the first answer, the clock reads 1970.** That is not an error: the real time counter
simply starts at zero. Comparing against a date in the recent past is the standard way to ask "has
the answer arrived yet":

.. code-block:: cpp

   time_t now = time(nullptr);
   if (now < 1700000000) {          // about November 2023
     Serial.println("the time has not arrived yet");
     return;
   }

**Formatting is a lookup, not a calculation.** ``localtime_r()`` fills a structure with year,
month, day, hour, minute and second already adjusted to the zone. The print then reads the fields,
with the two offsets a C date has always carried: ``tm_year`` counts from 1900 and ``tm_mon``
counts from 0:

.. code-block:: cpp

   struct tm local;
   localtime_r(&now, &local);
   Serial.printf("%04d-%02d-%02d %02d:%02d:%02d\n",
                 local.tm_year + 1900, local.tm_mon + 1, local.tm_mday,
                 local.tm_hour, local.tm_min, local.tm_sec);

**A dropped link means asking again.** The count lives in the board, so the clock keeps ticking
without the network; asking the server again only matters after a reboot or a long drop:

.. code-block:: cpp

   if (WiFi.status() != WL_CONNECTED) {
     connectWiFi();
     configTime(GMT_OFFSET, DST_OFFSET, NTP_SERVER);
     return;
   }

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change; the Serial Monitor is the output:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``GMT_OFFSET`` ``8 * 3600`` → ``0``
        - the printed hour jumps to UTC: the offset is the only difference
    *   - ``GMT_OFFSET`` → ``5 * 3600 + 1800``
        - half-hour zones exist, and seconds are how one is written
    *   - unplug the router after the first line
        - the clock keeps counting: the time came once and is kept locally
    *   - compare a line with your phone's clock
        - they agree to the second - the time came from the same kind of server

**Try it yourself.** No upload needed. Watch the monitor for ten seconds: the lines arrive at one
per second, and the last field is the only one that changes. Then reboot the board and watch the
"not arrived yet" lines again: the board does not remember the time across a reset, so it asks
every time.

**Further exercise.** Print the time in two zones at once by calling ``localtime_r`` twice with
different offsets. It is the same instant and two answers, which is the clearest way to see that a
time zone is a display choice.

4. Troubleshooting
------------------

**``the time has not arrived yet`` repeats forever.**

* **Cause:** the NTP server is unreachable, or the Wi-Fi link never came up.
* **Solution:** confirm the previous lesson connects, then check whether your network blocks UDP
  port 123. Some school and office networks do.

**The time is correct but the date reads 1970.**

* **Cause:** nothing has arrived yet; the clock is still counting from zero.
* **Solution:** wait for the first sync, and check that the board is not being reset.

**The hour is wrong by a whole number of hours.**

* **Cause:** the GMT offset does not match your region, or daylight saving is ignored.
* **Solution:** set ``GMT_OFFSET`` to your zone in seconds, and ``DST_OFFSET`` to ``3600`` if your
  region shifts by an hour in summer.

5. Summary
----------

The board keeps time now, and it did not need a battery:

* time comes from the network once, then the board counts on its own
* a time zone is a number in seconds; the daylight offset is a second number
* "not yet" is a state, not a failure - and it has a value you can check against

The clock is correct; the next lesson puts it on the little screen, where redrawing becomes the
interesting problem.
