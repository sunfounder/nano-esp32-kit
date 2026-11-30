.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

Chapter 8: Telegram & AI Control
================================

In this chapter, Telegram becomes the remote control for your Nano ESP32. You'll build a bot that answers with sensor readings, executes hardware commands, and sends camera photos to your phone — then add voice: send a Telegram voice message and let speech-to-text and an AI agent understand and act on it.

By the end of this chapter, you will be able to:

* Connect the Nano ESP32 to a Telegram bot
* Query sensor readings and control hardware from Telegram
* Send camera photos to your phone through Telegram
* Process Telegram voice messages with speech-to-text
* Control hardware with your voice through the full Telegram → STT → AI → GPIO pipeline

.. toctree::
   :maxdepth: 1

   01_telegram_remote_control
   02_who_is_allowed_to_talk
   03_ask_sensors_telegram
   04_a_command_router
   05_camera_photos_telegram
   06_ask_the_ai_from_telegram
   07_an_agent_in_your_pocket
