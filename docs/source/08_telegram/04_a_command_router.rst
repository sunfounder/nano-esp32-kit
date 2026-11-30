.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

04 A Command Router
===================

The goal of this lesson is to control **several devices from one bot**, by name. You send
``/lamp on`` and the lamp lights; ``/fan toggle`` and the fan changes state; ``/all off`` and
everything stops. Adding a fourth device takes one line of data, not a new branch of code.

Up to here each device was its own ``if``. One LED is one branch; a lamp, a fan and a pump are three
branches that all look the same, and by the fifth you are copying paragraphs and mistyping pins. The
fix is not a better ``if`` - it is to stop describing devices in the control flow at all. This sketch
keeps a **table**: each row is a device with a name, a pin, and a state. Commands no longer name code
paths; they name **rows**.

That changes how a message is read. ``/fan toggle`` is split into a **name** (``fan``) and a **verb**
(``toggle``); the table answers the first half, a small set of verbs answers the second, and the pin
write happens in one place for all devices. A name that is not in the table is not an error either:
the bot replies with the list it does have, so the person on the other end learns the vocabulary
without reading the sketch.

**What you will learn**

#. Describe devices as data - a name, a pin, a state - instead of as branches.
#. Split a message into a device name and an action, and resolve both.
#. Add a device by adding a row, and confirm the change with ``/devices``.

When you finish this lesson you will be able to extend a remote control without touching the code that
reads messages.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* a 2.4 GHz Wi-Fi network
* the bot and Chat ID from lesson 02
* an LED with a 220 Ω resistor on ``D2``, and a relay or fan signal on ``D3``
* nothing for the on-board LED, which is already connected

**Configuring the sketch**

Open ``nanoesp32code/08_telegram/04_a_command_router/04_a_command_router.ino`` and fill in the four
settings at the top:

* ``WIFI_SSID`` - the name of your 2.4 GHz network
* ``WIFI_PASS`` - its password
* ``BOT_TOKEN`` - the token from BotFather
* ``CHAT_ID`` - your Chat ID, as read in lesson 02

The devices themselves are configured in ``deviceTable``, further down: a name, a pin and a state for
each row.

**Running the project**

#. Wire the LED to ``D2`` and the relay signal to ``D3``. Power a relay module as its own data sheet
   requires, not from a GPIO pin.
#. Switch the extension board **off**, upload, switch it **on**, then press **RESET**.
#. In Telegram, send ``/devices``.

**Expected result**

The bot lists three names and their states. ``/lamp on``, ``/fan toggle`` and ``/all off`` each act on
the device they name, and ``/devices`` shows the new states.

.. note::

   The names ``led``, ``lamp`` and ``fan`` are only labels. Nothing on the board requires them; they
   are what you type, and they can be renamed by editing the table.

2. Code
-------

Open ``nanoesp32code/08_telegram/04_a_command_router/04_a_command_router.ino`` and upload it.

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi  ->  applyState() for every row  ->  send the device list

   loop      ->  getUpdates()
             ->  not the owner?          drop it, no reply
             ->  /devices  /start        send the list
             ->  /all off                every row off, then one reply
             ->  /<name> <verb>          find the row, change the state, applyState()

Every command ends in the same place - one row of the table, and one pin write - which is what makes
the sketch short.

**The device table**

Nothing else in the sketch knows which devices exist, so a device is added by adding a row:

.. code:: cpp

   struct Device {
     const char *name;
     uint8_t     pin;
     bool        on;
   };

   Device deviceTable[] = {
     { "led",  LED_BUILTIN, false },
     { "lamp", D2,          false },
     { "fan",  D3,          false },
   };
   const uint8_t DEVICE_COUNT = sizeof(deviceTable) / sizeof(deviceTable[0]);

**Routing a message**

The first space separates the device from the action, and each half is resolved separately - the name
against the table, the verb against three words:

.. code:: cpp

   String name   = body.substring(0, space);       // "fan"
   String action = body.substring(space + 1);      // "toggle"

   int index = findDevice(name);                   // row number, or -1 if there is no such row
   if (index < 0) { *reply = "No device called ..."; return false; }

   if (action == "on")          deviceTable[index].on = true;
   else if (action == "off")    deviceTable[index].on = false;
   else if (action == "toggle") deviceTable[index].on = !deviceTable[index].on;
   else { *reply = "I know on, off and toggle."; return false; }

   applyState(index);                              // the only place that writes a pin

``findDevice`` returns ``-1`` when the name is not in the table, which is why the next line tests
``index < 0`` before it is used as a subscript. ``toggle`` is the interesting verb: it needs no
argument because the current state is already in the row.

**An unknown device**

An unknown name gets a list, not an error. The reply is the table, formatted - and that command was not
written separately, it simply reads what is already there:

.. code:: cpp

   *reply = "No device called \"" + name + "\".\n" + deviceList();

.. note::

   **``applyState`` is called twice for a reason.** Once after a command, and once for every row
   during start-up. A device therefore comes up in the state the table records, rather than in
   whatever the pin happened to be doing before the board was reset.

.. literalinclude:: ../_code/08_telegram/04_a_command_router/04_a_command_router.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - send ``/devices``
        - three names and their states: the whole vocabulary in one reply
    *   - send ``/lamp on``, then ``/devices`` again
        - ``lamp - on``. The state lives in the table, not in your memory.
    *   - send ``/pump on``
        - "No device called pump", followed by the list
    *   - send ``/all off``
        - every row set to off, in one message
    *   - add a fourth row on ``D4``
        - it works immediately: no new branch and no new command
    *   - send ``/fan toggle`` twice
        - on, then off: one verb, two occurrences

**Further exercise.** Accept a count - ``/fan toggle 3`` - so the third press leaves the fan on. That
requires reading a number out of the argument, which is the point at which a command router starts to
need a grammar.

4. Troubleshooting
------------------

**"No device called …" although the name looks right.**
 * *Cause:* a trailing space, or a capital letter; names are compared exactly.
 * *Solution:* the reply lists the names - copy one from there.

**The LED on ``D2`` never lights, while the on-board one does.**
 * *Cause:* the pin named in the row and the pin you wired are different, or the LED is reversed.
 * *Solution:* check the table against the wiring. An LED the wrong way round is simply dark.

**Everything switches briefly at boot.**
 * *Cause:* ``applyState`` runs for every row during start-up.
 * *Solution:* this is intended - a device should come up in the state the table records.

**A stranger can switch the devices.**
 * *Cause:* ``CHAT_ID`` was removed, or the sketch was built from an older copy.
 * *Solution:* keep the check. This is the lesson where an unauthorised chat could do real things.

5. Summary
----------

* A device is a row: a name, a pin and a state, held in a table rather than in a branch.
* A command is a name plus a verb, and the table resolves both halves independently.
* Adding a device is adding a row; listing devices is reading the table back.

Lesson 05 adds the camera to the same bot: the device stops switching things and starts showing what
it sees.
