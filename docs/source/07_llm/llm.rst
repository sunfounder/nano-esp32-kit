.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

Chapter 7: LLM & AI Agents
==========================

This chapter brings large language models and vision AI to your Nano ESP32. You'll connect the board to an LLM, chat with it from the TFT, give it sensor context so it can advise on your environment, and send camera images to a vision AI that describes what it sees.

By the end of this chapter, you will be able to:

* Call an LLM API from the Nano ESP32
* Build a text AI assistant with the TFT as its face
* Feed sensor data into prompts for environment advice
* Send camera images to a vision AI and read its answers
* Build AI applications like a plant doctor and a security assistant

.. toctree::
   :maxdepth: 1

   01_connect_nano_esp32_llm
   02_understanding_sensor_data_with_ai
   03_control_hardware_with_ai
   04_remember_what_happened
   05_display_ai_responses_on_the_tft
   06_give_it_eyes
   07_your_own_agent
