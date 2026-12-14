.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

04 Remember What Happened
=========================

The goal of this lesson is to make the board **remember**. You give it one goal, then a second one that
refers to the first - "and now make it darker" - and it knows what you mean.

Every lesson so far started from nothing: one request, one answer, and the board forgot both. The model
itself has no memory either; each request is independent. Memory is therefore not a feature you switch
on, it is a **list you keep** and send again with every request.

That has two consequences, and this lesson is mostly about them. The list makes follow-up questions
possible. It also makes every request more expensive, and it grows without limit unless something
trims it - so a conversation needs a memory *and* a bin.

**What you will learn**

#. Keep a conversation between goals, instead of starting from nothing.
#. See what the history costs, with a message counter and a token total.
#. Trim the history when it grows, and keep the instructions that matter.
#. Compare the same follow-up with the memory intact and after ``clear``.

By the end of this lesson you will have a device you can talk to across several goals, and a clear idea
of what that convenience costs.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* a 2.4 GHz Wi-Fi network
* the API key used in lesson 01
* a light sensor (phototransistor) and a 5.1 kΩ resistor
* the on-board LED, which needs no wiring

**Wiring the sensor**

The phototransistor is the sensor of the light projects: the **short** leg is the collector and
goes to ``3V3``, the **long** leg goes to ``A2`` and to the **5.1 kΩ** resistor, whose other end
reaches ``GND``. More light raises the emitter current, which raises the voltage on ``A2``.

**Configuring the sketch**

Open ``07_llm/04_remember_what_happened/04_remember_what_happened.ino`` and check the
settings:

* ``WIFI_SSID``, ``WIFI_PASS`` - your network
* ``AI_KEY``, ``AI_MODEL``, ``AI_PATH`` - the three lines from lesson 01
* ``LIGHT_PIN`` - ``A2``, the pin every light project uses
* ``MAX_MESSAGES`` - ``24``, the most messages the history may hold

**Running the project**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Open the **Serial Monitor** at **115200**, set the line ending to **Newline**.
#. Type ``check the light in here`` and press Enter.
#. Type ``and now make it darker`` and press Enter.
#. Then type ``clear``, followed by the same follow-up again.

**Expected result**

Each goal prints what was sent, how much history travelled with it, and what came back:

.. code-block:: text

   --- sent to the model -------------------------------
   goal  : check the light in here
   tools : read_light, set_led
   history: 2 messages before this goal
   ...
   The light reads about 18 percent, so it is dim in here.

   --- sent to the model -------------------------------
   goal  : and now make it darker
   tools : read_light, set_led
   history: 7 messages before this goal
   ...
   I switched the on-board LED off, so the light should be lower now.

The second goal was understood because the first one travelled with it. After ``clear``, the same
sentence is treated as a new subject.

.. warning::

   The history is re-sent with every request, so each goal costs more than the one before it, and the
   board makes requests for as long as it is powered. Stop the program when you are not using it, and
   keep the key private.

2. Code
-------

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi  ->  start a conversation with a system message
   loop      ->  read a line from the Serial Monitor
             ->  "clear"          forget the conversation, keep the instructions
             ->  "tokens"         print the total spent so far
             ->  anything else    it is a goal:
                    append it to the history
                    loop the model until it answers
                    append the answer as well
                    trim the history if it grew too long

**A goal is added, not sent**

That one line is the whole of the memory. The goal joins the list, and the list is what goes out:

.. code:: cpp

   void runGoal(const String &goal) {
     addMessage("user", goal);
     ...
     addMessage("assistant", answer.text);     // the answer stays too
     trimHistory();
   }

Because the previous exchange is still in ``messagesJson``, the model can resolve words like "it" and
"that" against the earlier goal. Delete the list, and the same sentence becomes a new subject.

**The history has a bin**

A conversation never ends on its own, so the list has to. The system prompt is never dropped - it is
element zero:

.. code:: cpp

   while (list.size() > MAX_MESSAGES) {
     list.remove(1);                              // keep index 0: the instructions
     Serial.println("   (oldest exchange dropped)");
   }

Dropping the oldest exchange is the simplest policy and it is honest: the model forgets the beginning
before it forgets the middle. A summary instead of a drop is a small change and a large improvement, and
it is left as an exercise.

**Memory made visible**

Two commands exist so the cost is not invisible:

.. code:: cpp

   if (lower == "clear")        { freshConversation(); ... }
   else if (lower == "tokens")  { Serial.printf("%ld tokens in total so far\n", totalTokens); }

``history:`` in the log is the number of messages carried into the current goal, and
``(oldest exchange dropped)`` tells you when the bin started working. Without those three numbers,
memory is a feeling; with them it is a measurement.

.. note::

   **A goal that fails keeps its question in the list.** The question is appended before the request is
   sent, so if the request fails the list holds a question with no answer. That is harmless for a demo
   and confusing for a long conversation - the Telegram version of this sketch in chapter 8 takes the
   question back out on failure.

.. literalinclude:: ../_code/07_llm/04_remember_what_happened/04_remember_what_happened.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - give a goal, then a follow-up that refers to it
        - the follow-up is understood: the earlier exchange travelled with it
    *   - read the ``history:`` line of each goal
        - it climbs by about four per goal - question, request, result, answer
    *   - type ``tokens`` after every goal
        - the total grows faster than the number of goals
    *   - type ``clear``, then the same follow-up
        - it has no idea what "it" refers to
    *   - set ``MAX_MESSAGES`` from ``24`` to ``8``
        - ``(oldest exchange dropped)`` appears early and it forgets mid-conversation

**Try it yourself: ask it about itself**

After two goals, type ``what did I just ask you?``. With the history in place it answers correctly. Type
``clear``, then ask the same question: it cannot know. Memory here is not a property of the model, it is
the list you chose to send.

**Further exercise.** Instead of dropping the oldest exchange, replace the three oldest with one message
that summarises them, written by the sketch itself. Ask the model for that summary, store it, and drop
the originals. That is what production assistants do, and it is a surprisingly small change.

4. Troubleshooting
------------------

**problem: … (HTTP 401)**
 * *Cause:* the key does not belong to ``AI_PATH``.
 * *Solution:* key, model and path from the same provider.

**empty reply (HTTP 200, content-length -1)**
 * *Cause:* a chunked body this core cannot read.
 * *Solution:* ``http.useHTTP10(true)``, which ``ai_client.h`` already sets.

**(oldest exchange dropped) appears on the very first goal**
 * *Cause:* ``MAX_MESSAGES`` is too small for one exchange: the prompt, the question, the request, the
   result and the answer already exceed it.
 * *Solution:* at least six is workable; the default of 24 holds several goals.

**stopped: too many rounds**
 * *Cause:* the model kept asking for tools without answering.
 * *Solution:* restate the goal more plainly; the round limit is doing its job.

**Answers get worse as the conversation grows**
 * *Cause:* old instructions compete with new ones in a long list.
 * *Solution:* ``clear`` when you change subject. A long history of unrelated goals is noise, not memory.

5. Summary
----------

* Memory is the message list, kept between goals and re-sent with each request.
* A follow-up works because the earlier exchange is still in the list; ``clear`` is what makes it stop.
* Every request pays for the whole history, so memory has a price and needs a limit.
* Dropping the oldest exchange is the simplest policy; summarising it is the better one.

Lesson 05 takes the answer off the Serial Monitor and puts it on the board's own screen.
