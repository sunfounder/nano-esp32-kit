.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

02 Who Is Allowed to Talk
=========================

The goal of this lesson is to make the board obey **one chat only** - the one whose number is written
into the sketch. You send ``on`` and the LED lights. Any other chat sends ``on`` and receives nothing
at all: no refusal, no error, no reply of any kind.

Lesson 01 let the first chat that wrote become the owner, and forgot it on every reset. Here the
owner is a **constant in the sketch**, so a power cut cannot hand the board to a stranger.

The check sits at the receiving end, before the command is even read: every message carries the id of
the chat that sent it, and if that id is not yours, the message is dropped. The reply matters as much
as the check - a bot that answers "access denied" has told a stranger that a device exists, that it
is online, and that it is worth trying again. So this one says nothing at all.

**What you will learn**

#. Read your own chat id from the messages the board receives.
#. Compare the sender against a fixed owner before doing anything else.
#. Count the refused attempts, log them, and read them back with ``/report``.

When you finish this lesson you will be able to decide **who** may control a device, and not only
**how** it is controlled.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* a 2.4 GHz Wi-Fi network
* the bot created in lesson 01, and its token
* your **Chat ID** - a number, not a username

**Configuring the sketch**

Open ``nanoesp32code/08_telegram/02_who_is_allowed_to_talk/02_who_is_allowed_to_talk.ino`` and fill
in the four settings at the top:

* ``WIFI_SSID`` - the name of your 2.4 GHz network
* ``WIFI_PASS`` - its password
* ``BOT_TOKEN`` - the token from BotFather
* ``CHAT_ID`` - your Chat ID. If you do not know it yet, leave the placeholder for now: the next
  section shows how the board reports it.

**About the Chat ID**

Every Telegram chat has a number, its **Chat ID**: positive for a private chat, negative for a group.
This sketch reports your own - with the placeholder in place it obeys nobody, but it prints the id of
every message it receives.

**Running the project**

#. Switch the extension board **off**.
#. Upload the sketch, switch the board **on**, press **RESET**.
#. From your phone, send the bot ``hello``. The Serial Monitor prints:

   .. code:: text

      -----------------------------------------------
      CHAT ID : 123456789
      from    : Maker
      text    : hello
      -----------------------------------------------
      CHAT_ID is still the placeholder, so nobody may control this board.

#. Copy that number into ``CHAT_ID``, upload again, and send ``on``, ``/whoami`` and ``/report``.

**Expected result**

Once ``CHAT_ID`` is filled in, the board reports ``this board obeys one chat only: 123456789`` at
start-up. Your own messages are answered, and messages from any other chat produce nothing in
Telegram at all.

.. note::

   The placeholder is not the unsafe default of lesson 01. There, an empty setting meant "the first
   chat that writes owns the board". Here it means "nobody owns it yet" - the board listens, prints,
   and obeys no one. Both are worth seeing; only one of them is safe.

2. Code
-------

Open ``nanoesp32code/08_telegram/02_who_is_allowed_to_talk/02_who_is_allowed_to_talk.ino`` and
upload it.

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi  ->  CHAT_ID still the placeholder?
                                    yes -> print a banner, and obey nobody
                                    no  -> print "this board obeys one chat only: ..."

   loop      ->  getUpdates()
             ->  print      CHAT ID : ...     every message, whoever sent it
             ->  guard 1    placeholder?      count it, drop it, no reply
             ->  guard 2    not the owner?    count it, drop it, no reply
             ->  owner                        read the command and answer

The two guards therefore stand in front of everything else, and a stranger never reaches the command
handling at all:

**Guarding the loop**

Two comparisons, in this order:

.. code:: cpp

   Serial.printf("CHAT ID : %s\n", from.c_str());     // printed for anyone who writes

   if (!ownerKnown()) {                               // placeholder: learn mode
     Serial.println("CHAT_ID is still the placeholder, so nobody may control this board.");
     continue;                                        // no reply, and nothing is executed
   }

   if (from != String(CHAT_ID)) {                     // not the owner
     rejected++;
     remember(from);
     Serial.println("REFUSED - not the owner, and it gets no reply.");
     continue;                                        // skip the rest of the loop
   }

``from`` is the id of the chat that sent the message, and ``continue`` is what makes the silence
possible: the rest of the loop - the part that reads ``on`` and writes to the pin - is never
reached.

**Staying silent**

The stranger's message is dropped where it stands. A polite "access denied"
would confirm that a device exists and is online, which is information a stranger did not have:

.. code:: cpp

   // deliberately no reply: answering confirms that a device exists

.. note::

   **Two kinds of secret, and only one can be revoked.** The **token** proves the board may act as
   your bot: if it leaks, anyone can read the messages and post as you, and the remedy is ``/revoke``
   in BotFather, then a new token. The **chat id** is not a secret at all - anyone who has written to
   a bot can learn it. That is why the check has to sit on your side, and why it cannot be "fixed" by
   keeping the number quiet.

.. literalinclude:: ../_code/08_telegram/02_who_is_allowed_to_talk/02_who_is_allowed_to_talk.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - send ``/whoami``
        - ``You are chat 123456789`` - the only id the board will ever obey
    *   - message the bot from a second phone
        - no reply at all, and one ``REFUSED`` line on the Serial Monitor
    *   - send ``/report`` from your own phone
        - how many messages were refused, and by which chat ids
    *   - press RESET, then send ``on`` from the second phone first
        - still nothing: the owner is a constant now, not a race
    *   - put the placeholder back and upload
        - it runs, obeys nobody, and prints the id of every message

**Further exercise.** Send ``/revoke`` to BotFather and install the new token without changing
anything else. The board stops authenticating - which is what "the token is the bot" means. Restore
the old token and watch it recover.

4. Troubleshooting
------------------

**The board never gets as far as printing anything.**
 * *Cause:* it cannot reach Wi-Fi or the bot, so no message ever arrives.
 * *Solution:* the same number can be read without the board. Send the bot a message, open
   ``https://api.telegram.org/bot<YOUR_TOKEN>/getUpdates`` in a browser, and look for
   ``"chat":{"id":123456789``.

**It prints ``CHAT ID : ...`` but never answers.**
 * *Cause:* ``CHAT_ID`` is still the placeholder, so the board obeys nobody.
 * *Solution:* copy that number into ``CHAT_ID`` and upload again.

**``REFUSED - not the owner`` for your own messages.**
 * *Cause:* the id does not match - a stray space, or the **bot's** id (the digits before the colon
   in the token) instead of your chat's.
 * *Solution:* read the ``CHAT ID`` line the board just printed, and copy that number exactly.

**A friend reports that the bot is dead.**
 * *Cause:* it is not dead, it is ignoring them, which is the intended behaviour.
 * *Solution:* ``/report`` shows that they tried. Allowing them is a design decision, and it means a
   second permitted id in the sketch.

5. Summary
----------

* The owner is a constant in the sketch, so a reset can no longer hand the board to a stranger.
* Every message prints its chat id; anything from another chat is refused, and refused silently.
* The token and the chat id are different kinds of secret, and only one of them can be revoked.

Lesson 03 gives the board something to say on its own: a sensor report, sent without being asked.
