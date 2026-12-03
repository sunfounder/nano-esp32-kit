.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

Download the Code
=================

Every project of this course is a plain Arduino sketch, and all of them live in one public repository:

.. code-block:: text

   https://github.com/sunfounder/nano-esp32-kit

This page is the reference for that repository: where it is, what is inside it, and how to keep it
current. The steps that get the first sketch running are on :doc:`/get_start/first_run`.

1. Two ways to get it
---------------------

**As a ZIP file**

#. Open https://github.com/sunfounder/nano-esp32-kit in a browser.
#. Click the green **Code** button and choose **Download ZIP**.
#. Unzip the file somewhere you can find again, for example ``Documents\nano-esp32-kit``.

**With Git**

If you have Git installed, one command does the same thing and makes later updates easy:

.. code-block:: text

   git clone https://github.com/sunfounder/nano-esp32-kit.git

2. What is inside
-----------------

The folders are the chapters of this book, in the same order, and every lesson has a folder of its
own:

* ``01_basic`` — Arduino and electronics basics
* ``02_sensors`` — sensors and smart devices
* ``03_tft`` — the display and interactive applications
* ``04_iot`` — Wi-Fi, Bluetooth and IoT
* ``05_camera`` — camera and smart vision
* ``06_edge_ai`` — data and edge AI
* ``07_llm`` — language models and agents
* ``08_telegram`` — Telegram and remote control

Inside a chapter folder, each lesson is a folder named after the lesson, and that folder holds one
sketch with the same name:

* ``01_basic/01_hello_nano_esp32/01_hello_nano_esp32.ino``
* ``01_basic/02_blink_an_led/02_blink_an_led.ino``
* ``01_basic/03_traffic_light/03_traffic_light.ino``

The folder name and the name of the ``.ino`` file **must stay identical**. The Arduino IDE loads a
sketch as a folder, and it refuses to open a file whose folder has a different name.

3. Which file belongs to a lesson
---------------------------------

Every lesson page names the file it uses, in its Code section, so you never have to guess. Open it
with **File > Open** and pick the ``.ino`` file itself — opening the lesson folder does not work.

A sketch never needs a second file next to it: whatever a lesson uses beyond the board package is
either in the board package or installed once as a library, which is the same for every sketch.

4. Keep the original, edit a copy
---------------------------------

The downloaded files are the reference version: their line numbers match the listings in this book.
When you change something and want to keep the change, use **File > Save As** and give the sketch a
new name — the IDE creates the matching folder for it. The reference copy then stays intact, and you
can always compare your version with it.

5. Keep the code up to date
---------------------------

The repository is corrected as the course is edited, so a copy from a few months ago is not the copy
the pages describe. With Git, one command in the repository folder fetches the current state:

.. code-block:: text

   git pull

With the ZIP download, delete the old folder and unzip the new download in its place. Your own
versions survive either way, because you saved them under new names in step 4.

.. note::

   The three modules on the expansion board — display, camera, card slot — are driven by a library that
   is installed once in the IDE rather than downloaded with the code. It is described on
   :doc:`/get_start/libraries`.
