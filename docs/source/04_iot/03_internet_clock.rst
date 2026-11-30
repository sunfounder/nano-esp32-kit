.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

03 Internet Clock
=================

*You will make the board keep the correct date and time - ticking once a second, on a board
that has no clock of its own - and read it on the Serial Monitor.*

**Reading it is all this lesson does.** Putting the clock on the panel is the next lesson, and
its problem is not the time but the redrawing.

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

Nothing to install: the Wi-Fi stack and the time functions ship with the board
package. No account and no key are involved in this lesson.

**Wiring**

No wiring. The board needs a 2.4 GHz network with internet access, and the same
credentials as the previous lesson.

2. Code
-------

Open the sketch of this lesson, ``nanoesp32code/04_iot/03_internet_clock/03_internet_clock.ino``, and
upload it.

**Asking once is enough.** ``configTime()`` tells the time library which server to
use and which offset to apply. From then on the board keeps counting with its own
timer, so an NTP request every second would be wasteful and rude:

.. code:: cpp

   configTime(GMT_OFFSET, DST_OFFSET, NTP_SERVER);

**The time zone is a number, not a guess.** ``GMT_OFFSET`` is in seconds, so UTC+8 is
``8 * 3600`` and UTC-5 is ``-5 * 3600``. The second value is the daylight saving
offset, and it stays ``0`` in regions that do not use one. Getting this wrong is the
most common reason a clock is "off by hours but otherwise correct".

**Before the first answer, the clock reads 1970.** That is not an error: the real time
counter simply starts at zero. Comparing against a date in the recent past is the
standard way to ask "has the answer arrived yet":

.. code:: cpp

   time_t now = time(nullptr);
   if (now < 1700000000) {          // about November 2023
     Serial.println("the time has not arrived yet");
     return;
   }

**Formatting is a lookup, not a calculation.** ``localtime_r()`` fills a structure with
year, month, day, hour, minute and second already adjusted to the time zone:

.. code:: cpp

   struct tm local;
   localtime_r(&now, &local);
   Serial.printf("%04d-%02d-%02d %02d:%02d:%02d\n", ...);

One detail worth knowing: ``tm_year`` counts from 1900 and ``tm_mon`` from 0, which is
why the print adds 1900 and 1. Those two off-by-one mistakes are the second most common
bug in clock code.

.. literalinclude:: ../_code/04_iot/03_internet_clock/03_internet_clock.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.** One thing at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - ``GMT_OFFSET`` ``8 * 3600`` → ``0``
        - the printed time becomes UTC: the offset is the only difference
    *   - ``GMT_OFFSET`` → ``5 * 3600 + 1800``
        - half hour timezones exist, and seconds are how you express one
    *   - disconnect the network after the first read
        - the time keeps running: the offset is kept locally, not fetched each time
    *   - compare with your phone clock
        - they agree to the second - the time came from the same kind of server


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - watch for ten seconds
        - one line per second, and the seconds field increments by one
    *   - change ``GMT_OFFSET`` to ``0 * 3600``
        - the printed time moves to UTC, which is a jump of several hours
    *   - reboot the board
        - it waits for the network again, then returns to the correct time
    *   - disconnect the router after the time has arrived
        - the clock keeps running, because it counts locally — only the sync stops

**Challenge.** Print the time in two zones at once by calling ``localtime_r`` twice with
different offsets. It is the same instant and two answers, which is the clearest way to
see that a time zone is a display choice.

4. Troubleshooting
------------------

**The console repeats** ``the time has not arrived yet``.
 * *Cause:* the NTP server is unreachable, or the Wi-Fi link never came up.
 * *Solution:* confirm the previous lesson connects, then check whether your network
   blocks UDP port 123. Some school and office networks do.

**The time is correct but the date is 1970-something.**
 * *Cause:* nothing has arrived yet; the clock is still counting from zero.
 * *Solution:* wait for the first sync, and make sure the sketch is not being reset.

**The hour is wrong by a whole number of hours.**
 * *Cause:* the GMT offset does not match your region, or daylight saving is ignored.
 * *Solution:* set ``GMT_OFFSET`` to your zone in seconds and ``DST_OFFSET`` to ``3600``
   if your region shifts by an hour in summer.

5. Summary
----------

* Time comes from the network once, then the board counts on its own.
* A time zone is a number in seconds; the daylight offset is a second number.
* "Not yet" is a state, not a failure — and it has a value you can check against.

Next the network will deliver something less exact but more interesting: real weather
for a city you choose, wrapped in JSON.
