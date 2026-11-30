.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

01 Telegram Remote Control
==========================

The goal of this lesson is to **control the LED on the board from your phone**. You send one command
in a Telegram chat and the LED turns on or off - even when the phone and the board are not on the
same network.

Telegram is a free messaging application. It also lets you create a **bot**: an account that is run
by a **program** instead of by a person. There is no password to sign in with - you are given a
**Bot Token** instead, and any program that holds that token **acts as that bot**. In this lesson,
the program runs on the board.

The communication runs **the other way round**. The board opens **no port at all**; about once a
second it **asks the Telegram servers whether anything new has arrived**, and acts on what it finds.
All it needs is one connection **out** - no router configuration, no port forwarding, no public
address, and no server of your own. The chat window is the control interface, and no separate app
has to be written.

**What you will learn**

#. Create a Telegram bot and copy its Bot Token.
#. Write a program that receives messages on the board and reads the commands in them.
#. Send commands from your phone and switch the LED on and off.

When you finish this lesson you will be able to use Telegram as the remote control for your own IoT
projects.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* a 2.4 GHz Wi-Fi network
* a phone with Telegram, and no bot yet

**Creating the bot and copying the token**

#. In Telegram, search for ``@BotFather`` and start it. It carries a blue verified mark; imitations
   exist.

   .. figure:: img/botfather_search.png
      :width: 60%
      :align: center

      The result to look for: BotFather, with a blue verified mark after the name.

#. Send ``/newbot``.
#. It asks for a **name** - anything, for example ``My Desk Lamp``.
#. It asks for a **username**, which must be unique and must end in ``bot`` - for example
   ``my_desk_lamp_bot``.
#. It replies with a token in this form:

   .. code:: text

      123456789:AAEQDmtU6EljMBT4tO3bepT95Uel_A_iKqk

   This token **is** the bot. Anyone who holds it can read your messages and post as your bot, so
   treat it as a password rather than a name.

If the token is lost, send ``/mybots`` to BotFather and choose ``API Token``. If it has been leaked,
send ``/revoke``: a new token is issued and the old one stops working immediately.

**Configuring the sketch**

Open ``nanoesp32code/08_telegram/01_telegram_remote_control/01_telegram_remote_control.ino`` and fill
in three of the four settings at the top:

* ``WIFI_SSID`` - the name of your 2.4 GHz network
* ``WIFI_PASS`` - its password
* ``BOT_TOKEN`` - the token from BotFather
* ``CHAT_ID`` - **leave it empty** for this lesson; the next section explains why

**Which chat may talk to the board**

With ``CHAT_ID`` empty, the first chat that writes to the bot becomes the owner, and the Serial Monitor
prints the number so it can be copied into ``CHAT_ID`` later. This is convenient here and unsuitable
for a device that runs unattended; lesson 02 exists because of it.

**Running the project**

#. Switch the extension board **off**.
#. Upload the sketch, switch the board **on**, then press **RESET**.
#. In Telegram, open the bot and send ``/start``, then ``on``, ``off`` and ``status``.

**Expected result**

The Serial Monitor shows ``connected, address 192.168.…`` and the LED blinks once as a greeting. Each
command is answered in the chat:

.. figure:: img/chat_commands.png
   :width: 55%
   :align: center

   The whole conversation so far: ``/start`` greets by name, ``on`` and ``off`` switch the LED, and
   anything else is refused with the list of words the bot knows.

2. Code
-------

Open ``nanoesp32code/08_telegram/01_telegram_remote_control/01_telegram_remote_control.ino`` and
upload it.

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi  ->  loop:
                                   getUpdates()      ask Telegram for anything new
                                   for each message  who sent it, and what does it say
                                   answer it         on / off / status / anything else
                                -> wait one second, then ask again

Nothing on the board is listening: no server, no open port, only this loop. The sections below follow
it in the order the program runs.

**Polling Telegram**

The board asks for anything new, handles what has arrived, and asks again:

.. code:: cpp

   int count = bot.getUpdates(bot.last_message_received + 1);   // how many are new?

   while (count) {
     for (int i = 0; i < count; i++) {
       // bot.messages[i] holds chat_id, from_name and text
     }
     count = bot.getUpdates(bot.last_message_received + 1);
   }

Each call returns the **number** of messages that arrived, and leaves them in ``bot.messages[]``.
Zero means nothing is new, and the loop runs again a second later. ``last_message_received`` is the
id of the newest message already handled, so asking for ``last_message_received + 1`` means "anything
after that one" - which is why the same ``on`` is never acted on twice.

**Choosing the owner**

If nobody owns the board yet, the first message to arrive decides that too:

.. code:: cpp

   if (allowedChat.length() == 0) {
     allowedChat = from;                     // the first chat wins, until the next reset
     Serial.printf("this bot now answers only chat %s - copy that number into CHAT_ID\n",
                   allowedChat.c_str());
   }

From then on every other chat is refused. The value lives in RAM, so a RESET empties it again and
the next chat to write takes over.

That is convenient for a first run and a real problem for a device. Anyone who learns the bot's name
can try to be first; after a power cut, whoever writes soonest owns your lamp.

.. note::

   **Why the reply to a stranger is wrong.** Any chat that is not the owner receives
   ``This bot belongs to someone else.`` The sentence is polite and it is a mistake: it tells a
   stranger that a device exists, that it is online, and that it is worth trying again. Lesson 02
   replaces it with silence and explains why silence is the correct answer.

.. literalinclude:: ../_code/08_telegram/01_telegram_remote_control/01_telegram_remote_control.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - send ``/start``
        - a greeting by name, and the LED blinks once
    *   - send ``on``, then ``status``
        - the LED lights, and the bot reports ``on`` because it reads the pin back
    *   - send ``hello``
        - "I only understand on, off and status." The bot is a list of words, not a mind.
    *   - press RESET, then send ``off`` from a second Telegram account
        - that account becomes the new owner; the board kept no memory of the first
    *   - turn the phone's Wi-Fi off and send ``on`` over mobile data
        - it still works: only the board needs Wi-Fi, and only outwards

**Further exercise.** Switch the laptop's Wi-Fi off and send ``status``. The board keeps polling
until it can reach Telegram again; there is no connection for it to lose, only a request that fails
and is retried.

4. Troubleshooting
------------------

**No reply, and the Serial Monitor shows an address.**
 * *Cause:* another chat already became the owner, or the message went to a different bot.
 * *Solution:* press RESET and send ``/start`` from the phone that should own the board; confirm the
   token belongs to the bot being messaged.

**``fill in BOT_TOKEN first``.**
 * *Cause:* the token line still reads ``your-bot-token``.
 * *Solution:* copy the whole token, including the digits and the colon before them.

**``no Wi-Fi`` after the dots.**
 * *Cause:* a 5 GHz network, a typo, or a captive portal on a school network.
 * *Solution:* this board is 2.4 GHz only. A phone hotspot is a valid fallback.

**Two boards in the same house stop answering.**
 * *Cause:* one token and two boards polling; Telegram delivers each message to whichever asks first.
 * *Solution:* one bot per board - ``/newbot`` again, and a second token.

5. Summary
----------

* The board polls Telegram, so it needs no open port and no router configuration.
* A token is a password: it can be revoked, and it should never be pasted into a document.
* The first chat to write becomes the owner, and a RESET throws that ownership away.

The last of those three is the problem the next lesson solves: one owner, fixed in the sketch,
instead of whoever happens to write first.
