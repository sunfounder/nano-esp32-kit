.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _the_classifier_you_download:

08 The Classifier You Download
==============================

*You will download the trained classifier as an Arduino library, feed it frames from the camera
and watch it name the three things on the Serial Monitor.*

.. note::

   **Still open: the generated library.** This page follows the same form as the rest of the
   chapter. The sketch is still a placeholder until the Edge Impulse project is deployed and its
   Arduino library is installed; the generated header name, the label order and the real scores are
   filled in then.

**What is new here.** The previous lesson trained the model in the browser. This one brings it
back to the board: the deploy screen wraps the trained model in an Arduino library, and the sketch
feeds that library one camera frame at a time.

In this lesson, you will build:

* the trained model, downloaded as an Arduino library
* a sketch that takes a frame from the camera and asks the model about it
* the three scores in the Serial Monitor, one per press

1. Setup
--------

**What You Need**

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32 + Nano ESP32 Camera Extension Board
        - \-
    *   - the camera module, already fitted to that board
        - \-
    *   - a microSD card, FAT32, in the card slot
        - \-
    *   - the three things the model was trained on
        - \-
    *   - the computer that has the Edge Impulse project open
        - \-

**Software Requirements**

The library downloaded from the Edge Impulse project, installed as the Deploy screen describes,
plus **SunFounder Nano ESP32 Extension** as in the previous camera lesson. The board package and
pin-numbering setting are on :doc:`/get_start/first_run`.

**Wiring**

No wiring: the camera module and the card slot are part of the expansion board. Insert the card
**label up**; the panel is not used in this lesson.

2. Code
-------

#. *To be written - install the downloaded library, open the sketch, switch the board off, upload,
   switch it on, RESET, open the Serial Monitor at 115200.*

**Expected result**

*To be written - one line per press with the three label scores, and the library's own inference
time and RAM report.*

The deployed library gives the sketch a header name and the model's label order; both are
project-specific. The finished sketch sets them at the top, takes one JPEG frame per press, turns
it into the model's input and prints the scores. The sketch in the code folder is still the
placeholder; its literal listing is kept here so the page and the delivered file stay together:

.. literalinclude:: ../_code/06_edge_ai/08_the_classifier_you_download/08_the_classifier_you_download.ino
   :language: cpp
   :linenos:

**Program flow**

*To be written - power on, and the loop's path from camera frame to scores.*

.. figure:: img/deploy.png
   :width: 100%
   :align: center
   :alt: The path from the trained impulse to the Arduino library, the sketch, the camera frame and the three scores

   Illustrative: the deployment path the finished sketch follows.

The explanation paragraphs are to be written once the sketch is finished. Planned headings:

* **A model is a folder of C++.** The generated library, what is in it and what the sketch includes.
* **A camera frame becomes the input.** From the JPEG frame to the 96 x 96 input the model expects.
* **The scores are the softmax of the previous chapter.** The same three numbers, computed by
  trained weights instead of written ones.
* **The library reports its own cost.** Inference time and memory, and why they matter on a board.

3. Experiment
-------------

**Vary one thing at a time.** *To be written - rows on the score threshold, the object's distance
from the camera, and a fourth thing the model never saw.*

**Try it yourself.** *To be written.*

**Further exercise.** *To be written.*

4. Troubleshooting
------------------

*To be written - the literal strings the sketch and the library print: the missing header, the
board that runs out of memory, and a score that never goes above the threshold.*

5. Summary
----------

*To be written - the model as a library, the frame as its input, the score as the answer; then the
next chapter.*
