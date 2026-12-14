.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

03 Control Hardware with AI
===========================

The goal of this lesson is to **let the model act on the board**. You press BOOT, the model measures the
light, decides whether a lamp is needed, switches it, and reports what it did - and no brightness
threshold appears anywhere in the sketch.

Two halves make that work. The first is a **tool**: an action described in words, with a name and the
arguments it takes. The second is a **loop**: the model asks for a tool, the board runs it, the result
goes back to the model, and the model decides again - until it answers in words instead.

The model never touches a pin. Everything it can do is written in one function called ``runTool()``, and
that function is the only place in this sketch that writes to a GPIO. What the model owns is the
*choice* of which action to take and when; what your code owns is the *ability* to take it.

**What you will learn**

#. Describe two actions to a model as tools.
#. Read a tool request out of the reply instead of an answer.
#. Run the request, send the result back, and let the model carry on.
#. Bound the loop, so a confused model cannot run forever.

By the end of this lesson you will have a sketch in which the model decides the steps and the board
performs them - the pattern every agent in this chapter is built on.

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

Open ``07_llm/03_control_hardware_with_ai/03_control_hardware_with_ai.ino`` and check the
settings:

* ``WIFI_SSID``, ``WIFI_PASS`` - your network
* ``AI_KEY``, ``AI_MODEL``, ``AI_PATH`` - the three lines from lesson 01, from the same provider
* ``LIGHT_PIN`` - ``A2``, the pin every light project uses
* ``GOAL`` - the sentence the model is given, below the settings
* ``MAX_ROUNDS`` - ``6``, the most tool calls allowed for one goal

**Running the project**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Open the **Serial Monitor** at **115200**.
#. Wait for ``press BOOT and the model will check the room and act``, then press **BOOT**.

**Expected result**

The whole conversation is printed: what was sent, what the model asked for, what the board did, and the
final sentence.

.. code-block:: text

   --- sent to the model -------------------------------
   goal  : It might be too dark to read in this room. Check, and do what is needed.
   tools : read_light, set_led

   --- model -> board (parsed) -------------------------
   wants: read_light {}
   raw  : {"id":"call_9xK2mQ","name":"read_light","arguments":{}}
      -> measured raw 742 (18%)

   --- board -> model ----------------------------------
   result: {"raw":742,"percent":18}

   --- model -> board (parsed) -------------------------
   wants: set_led {"state":"on"}
      -> LED on

   --- board -> model ----------------------------------
   result: {"led":"on"}

   --- final answer ------------------------------------
   The light was low, so I switched the on-board LED on.
   (892 tokens)

Press BOOT again for a fresh measurement; each press is a new goal.

2. Code
-------

**Program flow**

.. code-block:: text

   power on  ->  join Wi-Fi  ->  wait for BOOT

   BOOT      ->  build the list: system prompt, then GOAL
              ->  repeat, at most MAX_ROUNDS times
                    ask the model
                    did it ask for a tool?
                      yes -> run it, append the result, ask again
                      no  -> print the sentence, done

**The tool list**

Everything the model knows about the hardware is these two entries. It has never seen a pin, and it
cannot see one now:

.. code:: cpp

   {"type":"function","function":{
     "name":"read_light",
     "description":"Read the light sensor. Returns 0 to 4095, higher is brighter.",
     "parameters":{"type":"object","properties":{},"required":[]}}}

``description`` is not documentation for the reader - it is the text the model chooses from. A vague
description produces a vague choice.

**A request instead of an answer**

The reply is a message whose ``content`` is empty and whose ``tool_calls`` is not. ``aiToolRound()``
fills one ``AiToolCall`` from it, which is all the sketch needs:

.. code:: cpp

   AiToolCall call;
   AiAnswer answer = aiToolRound(messagesJson, TOOLS_JSON, &call);
   if (!call.present) { Serial.println(answer.text); return; }   // it answered

   String result = runTool(call.name, call.arguments);
   appendToolExchange(call, result);                             // request + result, then loop

**The only code that touches a pin**

``runTool()`` is ordinary code: it reads a pin, or writes one, and returns a short JSON string as the
result. If you want to know what this sketch can do to your hardware, read that function and nothing
else.

.. code:: cpp

   if (name == "set_led") {
     bool on = arguments.indexOf("on") >= 0 && arguments.indexOf("off") < 0;
     digitalWrite(LED_PIN, on ? HIGH : LOW);
     return String("{\"led\":\"") + (on ? "on" : "off") + "\"}";
   }

.. note::

   **The loop needs a limit.** ``MAX_ROUNDS`` is not a magic number; it is the answer to "what if the
   model asks for the same tool forever?". A model that never finishes is usually a vague goal, but the
   sketch has to survive one either way.

.. literalinclude:: ../_code/07_llm/03_control_hardware_with_ai/03_control_hardware_with_ai.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - press BOOT with your hand over the sensor
        - it measures, finds the room dim, and switches the LED on
    *   - press BOOT again, hand away
        - the reading is higher and the LED is left alone: same code, different decision
    *   - change ``GOAL`` to "turn the lamp off"
        - it skips the measuring and asks for ``set_led`` directly
    *   - set ``MAX_ROUNDS`` to ``1``
        - it stops after one tool call and never finishes the goal
    *   - rename a tool in ``TOOLS_JSON`` but not in ``runTool()``
        - the request arrives, the board does not recognise it, and the result says so

**Try it yourself: make the board lie**

Change ``runTool()`` so ``read_light`` returns a fixed ``3000`` instead of the real reading. Press BOOT
and watch: the model now "sees" a bright room and leaves the LED off. It trusts the number it is given,
which is the power and the danger of the whole idea - the model reasons, but the board measures.

**Further exercise.** Change ``GOAL`` to "make it comfortable in here" and keep ``MAX_ROUNDS`` at six. The
model often measures, acts, and measures again - a goal it has to interpret, rather than a check it can
complete in one step.

4. Troubleshooting
------------------

**fill in AI_KEY at the top of this sketch**
 * *Cause:* the key line is still the placeholder, so the sketch stopped at start-up.
 * *Solution:* paste the key from lesson 01 and upload again.

**problem: … (HTTP 400), and the message mentions tools**
 * *Cause:* the model, or the endpoint, cannot call tools.
 * *Solution:* use a model documented as supporting function or tool calling.

**problem: … (HTTP 401)**
 * *Cause:* the key does not belong to ``AI_PATH``.
 * *Solution:* key, model and path from the same provider.

**stopped: the model kept asking for tools**
 * *Cause:* ``MAX_ROUNDS`` was reached. The goal was too vague for the model to finish.
 * *Solution:* say what you want plainly - "turn the light on" is a goal, "do something about the
   light" is a puzzle.

**Nothing switches, although the log shows wants: set_led**
 * *Cause:* ``runTool()`` writes to a pin other than the one you are watching.
 * *Solution:* it writes ``LED_BUILTIN``, the yellow LED on the board itself.

5. Summary
----------

* A tool is a description: a name, a purpose, and the arguments it takes.
* The model returns a request, not an answer; ``runTool()`` is the only code that acts on it.
* The loop - ask, run, report, ask again - is what turns a request into a decision.
* The limit on rounds is part of the design, not a safety net bolted on afterwards.

A rule with one threshold could switch this LED too. The model earns its place when the steps depend on
what it finds, and when a new goal needs no new branch in your sketch.

Lesson 04 gives the loop a memory, so a second goal can build on the first.
