.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

07 An Agent in Your Pocket
==========================

The goal of this lesson is to **act on the world from your phone**. You send ``turn the light on`` and
the LED lights; you send ``is it dark in here?`` and the board measures before answering; you send
``and now switch it off`` and it knows what "it" refers to.

The pieces already exist. Chapter 7 gave a model **tools**, so it can decide what to do instead of only
describing it. Chapter 8 gave the board a **channel** to your phone, and lesson 02 gave it a **guard**,
so that only one chat may use it. This lesson is those three ideas in one sketch, and the result is the
smallest useful agent in the book: a model you can reach from anywhere, which can switch a pin.

An agent that can act also has to be careful about who is asking. Everything that reaches the board
arrives as text from a chat, and only one chat is allowed to be understood as an instruction - the
guard therefore runs before the model is consulted at all.

**What you will learn**

#. Describe two tools to a model, in words rather than in code.
#. Run a loop that lets the model ask for a tool, and answers it.
#. Keep the history, so a follow-up sentence has a subject.
#. Restrict action to the owner's chat, before anything is executed.

When you finish this lesson you will have a device that can be asked for something in plain language,
from anywhere, and that will only listen to you.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* a 2.4 GHz Wi-Fi network
* the bot and Chat ID from lesson 02
* an API key for a model that can call tools
* a light sensor (phototransistor) and a 5.1 kΩ resistor on ``A2`` - the on-board LED is the lamp

**Configuring the sketch**

Open ``08_telegram/07_an_agent_in_your_pocket/07_an_agent_in_your_pocket.ino`` and fill
in the settings at the top:

* ``WIFI_SSID`` - the name of your 2.4 GHz network
* ``WIFI_PASS`` - its password
* ``BOT_TOKEN`` - the token from BotFather
* ``CHAT_ID`` - your Chat ID
* ``AI_KEY``, ``AI_MODEL``, ``AI_PATH`` - the three lines from chapter 7

The tools themselves are described further down, in ``TOOLS_JSON``, and implemented in ``runTool()``.

**Running the project**

#. Wire the sensor: the **short** leg to ``3V3``, the **long** leg to ``A2`` and through the 5.1 kΩ resistor to ``GND``.
#. Switch the extension board **off**, upload, switch it **on**, then press **RESET**.
#. In Telegram, send ``turn the light on``.

**Expected result**

The LED comes on, and the chat receives one short sentence saying so. Then send ``is it dark in
here?`` - it measures first - and ``and now switch it off``, which it understands without being told
what "it" is.

.. note::

   No card and no camera in this lesson, on purpose. One sensor and one LED are enough to show the
   whole loop, and nothing can fail here for a reason that is not the lesson.

2. Code
-------

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi  ->  start a conversation, and describe two tools to the model

   loop      ->  getUpdates()
             ->  not the owner?            drop it, before anything else
             ->  a sentence                add it to the history, then:
                   repeat, at most 5 times
                     ask the model
                     did it ask for a tool?
                       yes -> run it, append the result, ask again
                       no  -> send its sentence to the chat, and stop

**Two tools described in words**

Everything the model knows about the hardware is this text. It has never seen a pin:

.. code:: cpp

   {"type":"function","function":{
     "name":"set_led",
     "description":"Switch the on-board LED on or off.",
     "parameters":{"type":"object","properties":{
       "state":{"type":"string","enum":["on","off"]}},
       "required":["state"]}}}

**The loop per message**

A message is not one request; it is as many as the model needs. The loop ends when the model answers
instead of asking:

.. code:: cpp

   AiAnswer reply = aiToolRound(messagesJson, TOOLS_JSON, &call);
   if (!call.present) { sendLong(chat, reply.text); return; }    // it answered
   appendToolExchange(call, runTool(call.name, call.arguments)); // it acted, ask again

**Only the owner may act**

The guard runs before the model is consulted, so an unauthorised chat cannot even cause a request - and
it is never answered:

.. code:: cpp

   if (from != String(CHAT_ID)) {
     Serial.printf("REFUSED %s\n", from.c_str());
     continue;                       // no reply, and nothing is executed
   }

.. note::

   **The history is what makes "it" work.** Without it, ``and now switch it off`` is a sentence with no
   subject. With it, the model can see the earlier request, the tool it chose, and the result - which is
   what an agent is: a conversation that remembers what it did.

.. literalinclude:: ../_code/08_telegram/07_an_agent_in_your_pocket/07_an_agent_in_your_pocket.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - send "turn the light on"
        - the LED lights, and one sentence reports it
    *   - send "is it dark in here?" with your hand over the sensor
        - it measures first: the answer contains a number it did not invent
    *   - send "and now make it bright in here"
        - it knows which LED you mean, from the history
    *   - send "/clear", then "and now switch it off"
        - it has no idea what "it" is
    *   - send "make me a cup of tea"
        - it says it cannot: two tools, and neither of them makes tea
    *   - unplug the sensor and ask again
        - the reading floats, and it usually says it cannot trust the number

**Further exercise.** Add ``take_photo`` as a third tool, using the camera code from lesson 06 of
chapter 7. You then have a device that can look at something when you ask it to, from another city.

4. Troubleshooting
------------------

**It answers, but nothing switches.**
 * *Cause:* the model answered in words instead of calling ``set_led``.
 * *Solution:* the Serial Monitor shows every tool call. Ask more plainly - "turn the light on" is a
   goal, "do something about the light" is a puzzle.

**"I stopped after 5 steps".**
 * *Cause:* ``MAX_ROUNDS``. The model kept asking for tools without finishing.
 * *Solution:* restate the request; a model that loops is usually a vague goal, not a missing constant.

**"server said 400", and the message mentions tools.**
 * *Cause:* that model cannot call tools. This lesson needs one that can, unlike lesson 06.
 * *Solution:* use a model documented as supporting function or tool calling.

**A stranger's message does nothing at all.**
 * *Cause:* it is not the owner, and the guard drops it silently.
 * *Solution:* that is the intended behaviour; ``REFUSED`` on the Serial Monitor records the attempt.

5. Summary
----------

* A tool is a description; ``runTool()`` is the only code that touches a pin.
* A message is a loop: ask, run, report back, ask again, until the model answers.
* The history gives a follow-up sentence its subject.
* The owner guard runs first, so an unauthorised chat cannot cause a request at all.

This is the last lesson in the book. Send it ``turn the light on`` once more, and watch the board
instead of the phone.
