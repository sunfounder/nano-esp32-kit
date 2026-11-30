.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

06 Ask the AI From Telegram
===========================

The goal of this lesson is to hold a **conversation** with the board through Telegram. You type a
question in the chat and an answer arrives a few seconds later; you ask a follow-up, and it knows what
you were talking about.

Chapter 7 built a board that talks to a model and remembers the conversation. Chapter 8 built a board
that talks to your phone. This lesson joins the two, and almost nothing in it is new code: the model
is the one from chapter 7, and the transport is the one from lesson 01. What is new is that a **chat
window** is not the same medium as a Serial Monitor - a reply can be longer than a message, and a chat
has no `/ask` in front of every sentence.

So the sketch has to do three things besides carrying text: keep the history so a follow-up makes
sense, split an answer that is longer than one message, and treat a sentence without a command as a
question rather than as a mistake.

**What you will learn**

#. Keep the conversation, and trim it when it grows.
#. Split a long answer into several messages at a word boundary.
#. Let plain text act as a question, while keeping a few commands.
#. Drop a question that failed, so the history has no unanswered gaps.

When you finish this lesson you will have a chat bot on your desk that remembers what was said, and you
will know what that memory costs.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* a 2.4 GHz Wi-Fi network
* the bot and Chat ID from lesson 02
* an API key for a chat model, as used in chapter 7

**Configuring the sketch**

Open ``nanoesp32code/08_telegram/06_ask_the_ai_from_telegram/06_ask_the_ai_from_telegram.ino`` and fill
in the settings at the top:

* ``WIFI_SSID`` - the name of your 2.4 GHz network
* ``WIFI_PASS`` - its password
* ``BOT_TOKEN`` - the token from BotFather
* ``CHAT_ID`` - your Chat ID
* ``AI_KEY``, ``AI_MODEL``, ``AI_PATH`` - the three lines from chapter 7, all from the same provider

**Running the project**

#. Switch the extension board **off**, upload, switch it **on**, then press **RESET**.
#. In Telegram, send ``what is a GPIO pin?`` - no command, just a sentence.
#. Send a follow-up that refers to it, for example ``and what is the second one used for?``.

**Expected result**

The answer appears in the chat a few seconds after the question, and the follow-up is answered as a
continuation rather than as a new subject. ``/clear`` makes the bot forget, and ``/model`` reports which
model is in use.

.. note::

   Every question costs money, and a conversation costs more than a single question because the
   history is re-sent each time. The ``CHAT_ID`` check therefore matters here more than anywhere else
   in the book: it is the only thing standing between your key and a stranger.

2. Code
-------

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi  ->  start a conversation with a system message

   loop      ->  getUpdates()
             ->  not the owner?               drop it, no reply
             ->  /clear  /model  /help        commands
             ->  anything else                it is a question:
                    add it to the history
                    POST the whole history        -> one answer
                    add the answer to the history
                    trim the history if it grew
                    send the answer, in pieces if it is long

**Keeping the conversation**

The history is the memory. A question is appended rather than sent on its own, and the answer is
appended as well, so the next request carries both:

.. code:: cpp

   addMessage("user", question);
   AiAnswer reply = aiChat(messagesJson);      // the whole list goes out
   addMessage("assistant", reply.text);

**Splitting a long answer**

Telegram refuses a message longer than about four thousand characters, and a model writes paragraphs
of any length. The text is therefore cut at a space, so the pieces do not break a word:

.. code:: cpp

   int space = text.lastIndexOf(' ', start + take);
   if (space > (int)start) cut = space - start;

**Typing instead of a command**

A chat window invites sentences, so anything that does not begin with ``/`` is treated as a question.
``/clear``, ``/model`` and ``/help`` keep their meaning; an unknown command is reported as one:

.. code:: cpp

   } else if (lower.startsWith("/")) {
     bot.sendMessage(from, "Unknown command. /help lists them.", "");
   } else {
     bot.sendChatAction(from, "typing");       // the header, not a message
     answer(from, text);
   }

.. note::

   **A failed request is removed from the history.** The question is added before the request is sent,
   so a failure would leave a question with no answer in the list. The sketch takes it back out on
   error: a model that sees a dangling question tends to answer it twice.

.. literalinclude:: ../_code/08_telegram/06_ask_the_ai_from_telegram/06_ask_the_ai_from_telegram.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - ask a question, then "and the second one?"
        - the follow-up is understood, because the history is re-sent
    *   - send ``/clear``, then the same follow-up
        - it does not know what "it" means any more
    *   - send ``/model``
        - the model, the endpoint, and the number of messages kept
    *   - ask for a very long answer
        - it arrives as two or three messages, cut between words
    *   - set ``MAX_MESSAGES`` from ``16`` to ``4``
        - it forgets almost immediately: memory is a limit, not a feature
    *   - message from a second phone
        - no reply, and ``REFUSED`` on the Serial Monitor

**Further exercise.** Change the system prompt to answer in one sentence, then to answer as a pirate.
The history and the model stay the same; only the first message of the list changes.

4. Troubleshooting
------------------

**"The model did not answer: …"**
 * *Cause:* the request failed, and the reason follows the colon.
 * *Solution:* ``401`` is the key, ``400`` is usually the model name, an empty reply is the transport
   problem described in chapter 7.

**It forgot what we were talking about.**
 * *Cause:* ``/clear`` was sent, the board was reset, or the exchange aged out of ``MAX_MESSAGES``.
 * *Solution:* raise the limit slightly, and watch the token count rise with it.

**The bot answers strangers.**
 * *Cause:* ``CHAT_ID`` is still the placeholder.
 * *Solution:* fill it in and upload again - the sketch stops at start-up otherwise.

**Answers arrive twice.**
 * *Cause:* two boards polling the same bot token.
 * *Solution:* one token per board; ``/revoke`` and create a second bot.

5. Summary
----------

* The conversation is a list of messages that is re-sent with every question.
* A long answer is split at a word boundary, because a chat window is not a screen.
* Plain text is a question; a leading ``/`` makes it a command.
* Memory has a limit and a price, and a failed question is taken back out.

This bot talks, but it cannot act. Lesson 07 gives it hands.
