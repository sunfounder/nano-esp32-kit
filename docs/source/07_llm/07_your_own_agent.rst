.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

07 Your Own Agent
=================

The goal of this lesson is to build **one device that does the whole job**. You press BOOT and the board
measures the light, decides whether the plant needs the lamp, switches it, takes a photograph, keeps it,
and finishes with a sentence for you - and it remembers the previous visit.

Nothing here is new. The client came from lesson 01, the tools and the loop from lesson 03, the memory
from lesson 04, the camera from lesson 06, and the code that keeps a picture safely on the card from the
camera chapter. A final project is not a new idea; it is the right ideas in the right order, with the
boring parts already done.

What makes it a project rather than a demonstration is that the **policy is written in words**. The
threshold - thirty percent - is in the system prompt, not in a comparison, so changing what the device
does is a matter of editing a sentence.

**What you will learn**

#. Combine tools, a loop, a memory and a camera in one sketch.
#. Move the decision threshold out of the code and into the system prompt.
#. Keep a photograph before asking about it, so a failed request costs nothing.
#. Read the log as the agent's own account of what it did.

By the end of this lesson you will have a device that looks after something, and the pattern for building
the next one yourself.

1. Setup
--------

**Required components**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension Board
* the camera module, already fitted, and a microSD card formatted as FAT32
* a 2.4 GHz Wi-Fi network, and an API key for a model that can call tools
* a light sensor (phototransistor) and a 5.1 kΩ resistor
* an LED or a relay for the lamp, on ``D2``

**Wiring the sensor and the lamp**

Sensor: the **short** leg to ``3V3``, the **long** leg to ``A2`` and through the **5.1 kΩ** resistor
to ``GND``. Lamp: the signal leg to ``D2``, through a 220 Ω resistor if it is a bare LED. A relay
module is powered as its own data sheet says, not from a GPIO.

**Configuring the sketch**

Open ``07_llm/07_your_own_agent/07_your_own_agent.ino`` and check the settings:

* ``WIFI_SSID``, ``WIFI_PASS`` - your network
* ``AI_KEY``, ``AI_MODEL``, ``AI_PATH`` - the three lines from lesson 01
* ``LIGHT_PIN``, ``LAMP_PIN`` - ``A2`` and ``D2``
* ``MAX_ROUNDS``, ``MAX_MESSAGES`` - ``8`` and ``30``

The tools are described in ``TOOLS_JSON`` and implemented in ``runTool()``; the policy is the
``system["content"]`` string in ``freshConversation()``.

**Running the project**

#. Insert the card. Switch the expansion board **off**, upload, switch it **on**, press **RESET**.
#. Open the **Serial Monitor** at **115200**.
#. Press **BOOT**, read the visit, then press it again a minute later.

**Expected result**

.. code-block:: text

   --- sent to the model -------------------------------
   goal  : check the plant now and look after it
   tools : read_light, set_lamp, take_photo
   history: 2 messages before this visit
   --- model -> board (parsed) -------------------------
   wants: read_light {}
      -> light 742 (18%)
   --- board -> model ----------------------------------
   result: {"raw":742,"percent":18}
   --- model -> board (parsed) -------------------------
   wants: set_lamp {"state":"on"}
      -> lamp on
   --- board -> model ----------------------------------
   result: {"lamp":"on"}
   --- model -> board (parsed) -------------------------
   wants: take_photo {}
      -> saved /sdcard/PLANT_0001.JPG
   --- board -> model ----------------------------------
   result: {"photo":"/sdcard/PLANT_0001.JPG"}
   --- final answer ------------------------------------
   The plant was in dim light at 18%, so I switched the lamp on and photographed it.
   total tokens: 1487

The second visit starts with a larger ``history:`` and the answer may refer to the first one.

.. note::

   The photograph is taken by the camera chapter's code, called from a tool. A tool is not a special kind
   of function; it is an ordinary one whose description the model was allowed to read.

2. Code
-------

**Program flow**

.. code-block:: text

   power on  ->  mount the card, start the camera, join Wi-Fi, build the system prompt
   BOOT      ->  append "check the plant" to the history
              ->  loop, at most 8 times
                    ask the model
                    a tool?  -> run it, append the result, ask again
                    a sentence? -> print it, keep it, trim the history

**The tools**

Three actions, each described in one sentence. The model chooses among them; ``runTool()`` performs
whichever it asks for:

.. code:: cpp

   {"type":"function","function":{
     "name":"set_lamp",
     "description":"Switch the grow lamp on or off.",
     "parameters":{"type":"object","properties":{
       "state":{"type":"string","enum":["on","off"]}},
       "required":["state"]}}}

Adding a fourth tool means adding an entry to this list and a branch in ``runTool()``. Nothing else
changes, which is why the project can grow without being rewritten.

**The policy is a sentence**

Whether 30 percent counts as too dark is not a comparison in the code; it is a sentence the model reads
on every request:

.. code:: cpp

   system["content"] =
       "You are looking after a house plant. Tools: read_light, set_lamp, take_photo. "
       "Never guess a reading. If the light is below 30 percent, turn the lamp on; otherwise "
       "leave it off. Take one photograph per visit. Finish with one short sentence for the owner.";

Change ``30`` to ``70`` and the lamp comes on in a much brighter room. That is the whole edit, and it is
the clearest illustration in the book of what a system prompt is for.

**One visit is one loop**

.. code:: cpp

   for (uint8_t round = 1; round <= MAX_ROUNDS; round++) {
     AiAnswer answer = aiToolRound(messagesJson, TOOLS_JSON, &call);
     if (!call.present) { ... keep the sentence, trim, return; }
     appendToolExchange(call, runTool(call.name, call.arguments));
   }

The loop ends when the model answers instead of asking, and ``MAX_ROUNDS`` exists so a confused model
cannot run all night.

.. note::

   **The history is what makes the second visit different from the first.** Without it, every visit would
   start from "check the plant" and a photograph with no context. With it, the model can say the light is
   better than last time - which is the difference between a device that reacts and one that reports.

.. literalinclude:: ../_code/07_llm/07_your_own_agent/07_your_own_agent.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Vary one thing at a time.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - press BOOT twice, a minute apart
        - the second answer can refer to the first: the history travelled with it
    *   - change the threshold from ``30`` to ``70`` in the system prompt
        - the lamp comes on in a much brighter room. The policy is the sentence.
    *   - unplug the light sensor and press BOOT
        - the reading floats, and the model usually says it cannot trust it
    *   - disconnect the lamp signal and press BOOT
        - the log says the lamp is on while nothing happens: code cannot tell
    *   - look at the card afterwards
        - one ``PLANT_0001.JPG`` per visit, in order
    *   - set ``MAX_ROUNDS`` to ``1``
        - it reads the light and stops, because it never got a second step

**Try it yourself: change the job**

Rewrite the system prompt for a different job without touching anything else - for example: *"You look
after seedlings. Keep the light between 40 and 70 percent. Photograph the tray once per visit and report
only problems."* Press BOOT twice and watch the steps change. The tools are the same; the job is different.

**Further exercise.** Add a fourth tool that writes the visit's sentence to ``/sdcard/PLANT_0001.TXT`` next
to the photograph. The card then holds both what the device saw and what it concluded, and the next visit
could read it back - memory that survives a reset.

4. Troubleshooting
------------------

**camera did not start**
 * *Cause:* the camera is not detected, so the sketch stops in ``setup()``.
 * *Solution:* the expansion board switch, then reseat the ribbon cable, then RESET.

**could not save the photo**
 * *Cause:* the card is missing or not FAT32, so the tool cannot keep the picture.
 * *Solution:* format the card as FAT32 and reseat it.

**problem: … (HTTP 400), and the message mentions tools**
 * *Cause:* the model cannot call tools.
 * *Solution:* use one documented as supporting function or tool calling.

**stopped: too many steps**
 * *Cause:* ``MAX_ROUNDS`` was reached; the model kept asking for tools.
 * *Solution:* a clearer policy in the system prompt. "Look after it" is a puzzle; the three rules above
   are a job.

**The lamp stays on after the visit**
 * *Cause:* the policy says so. There is no timer - this device acts when you press the button.
 * *Solution:* change the sentence, or add a tool and a rule for turning it off.

5. Summary
----------

* A project is the earlier lessons in one sketch: client, tools, loop, memory, camera.
* The policy lives in the system prompt, so behaviour changes without touching the logic.
* The loop ends when the model answers, and ``MAX_ROUNDS`` bounds it.
* The history is what makes a second visit different from the first.

That is the end of the AI chapter. The same board is now ready for the last chapter, where it is
reachable from your phone instead of a USB cable.
