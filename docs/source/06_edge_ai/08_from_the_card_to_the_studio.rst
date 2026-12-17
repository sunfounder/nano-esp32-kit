.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _from_the_card_to_the_studio:

08 From the Card to the Studio
==============================

*You will take fifty pictures of each of three things with the camera, and see them arrive in
Edge Impulse Studio as a labelled dataset.*

**What is new here.** The first seven lessons of this chapter worked on numbers: one light reading
per sample, four features, six weights. Edge Impulse Studio is a training platform in a browser
that works on **pictures**: the photos go to it as an image dataset, and the image size, the
features and the model are chosen there instead of written in C++. This lesson takes the pictures
and hands them over. It is complete on its own - the camera sits on the expansion board and the
sketch starts it.

In this lesson, you will build:

* fifty pictures of each of three things, saved to the card with the label in the name
* a free Edge Impulse project of your own
* a labelled image dataset in the browser

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board - the camera is on it
* a micro SD card, FAT32, inserted in the board
* three things to photograph: two objects, say a cup and a phone, and the empty place they sit on
  (the third label is "none of the two")
* a computer with a card slot and a browser
* a lamp or another even light on the things, not a window behind them

**Software Requirements**

Install **esp_new_jpeg** from *Tools → Manage Libraries*, as the camera chapter describes. On the
computer you need only a browser: a free Edge Impulse account at https://studio.edgeimpulse.com is
the one part of the chapter with a sign-up.

**Pins the camera occupies**

The camera sits on the expansion board and is started by ``camera_setup.h``; no pin is wired by
hand and none is free to use.

**Configuring the sketch**

``LABEL`` at the top of the sketch names the thing you are photographing - ``"cup"``, ``"phone"``
or ``"none"`` - and becomes the name the files carry.

**Running the project**

#. Open the sketch: **File > Open**, then
   ``06_edge_ai/08_from_the_card_to_the_studio/08_from_the_card_to_the_studio.ino``.
#. Set ``LABEL`` to ``"cup"``, switch the expansion board **off**, upload, switch it **on**, then
   press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Point the camera at the cup and press **BOOT**: one picture per press. Take about fifty, and
   move the cup between presses - closer, farther, turned, from above.
#. Set ``LABEL`` to ``"phone"``, upload again, fifty more pictures. Then ``"none"``: fifty pictures
   of the empty place, with the other things around it.
#. Take the card out of the board and put it into the computer.

**Expected result**

.. code-block:: text

   From the Card to the Studio
   card mounted at 400 kHz
   sensor id  : 0x...
   camera mode: ...
   label = cup, press BOOT to take one picture
   /sdcard/cup.0001.jpg  23456 bytes
   /sdcard/cup.0002.jpg  23118 bytes

The two lines after the card are the camera's own report. Every press adds one line: the file it
wrote and how many bytes. The sizes are your pictures' and the readings of the camera's report are
your board's, so your numbers will differ. Fifty presses give ``cup.0001.jpg`` to
``cup.0050.jpg``; the other two labels get theirs the same way.

2. Code
-------

.. literalinclude:: ../_code/06_edge_ai/08_from_the_card_to_the_studio/08_from_the_card_to_the_studio.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           mount the card, start the camera, print the label
   loop      ->  BOOT held?  one frame from the camera, find a free name,
                             write the JPEG, give the frame back, second picture per press
             no: wait

**A frame is borrowed, then given back.** The camera has a buffer of a few frames, and the sketch
has to return each one or the camera stops answering. The three calls are the whole interface:

.. code-block:: cpp

   camera_fb_t *frame = nullptr;
   if (!cameraGrab(&frame)) { ... }      // one frame, or nullptr
   cameraSaveJpeg(frame, path);          // the frame, as a JPEG file
   esp_camera_fb_return(frame);          // always give the buffer back

**One picture per press.** ``BOOT`` is checked before anything else, and the wait at the end keeps
the press from being counted twice while the button is still down:

.. code-block:: cpp

   if (digitalRead(BUTTON_PIN) != LOW) {
     delay(20);
     return;
   }
   ...
   while (digitalRead(BUTTON_PIN) == LOW) delay(20);   // one picture per press

**The name carries the dot.** The file name is built from the label and a counter, and the dot in
it is not a typing habit:

.. code-block:: cpp

   snprintf(name, sizeof(name), "%s.%04u.jpg", LABEL, photoNumber);

Edge Impulse reads the label from a file name up to the first character that is not a letter, a
digit, a space, a dash or an underscore. ``cup.0001.jpg`` stops at the dot, so the label is
``cup``. The form with an underscore, ``cup_0001.jpg`` - the way the camera chapter names its
photos - keeps the underscore inside the label and would arrive as ``cup_0001``. If your pictures
came from an earlier lesson, rename the underscore to a dot before uploading.

**Nothing is ever overwritten.** Before writing, the sketch looks for a free name and counts up
until it finds one, so fifty presses of BOOT give fifty files:

.. code-block:: cpp

   snprintf(path, sizeof(path), "/sdcard/%s", name);
   FILE *probe = fopen(path, "r");
   if (probe == nullptr) break;          // the name is free
   fclose(probe);
   photoNumber++;

**Taking the pictures to the Studio**

#. Sign in at https://studio.edgeimpulse.com - create the free account first if you have none - and
   create a new project, with a name such as ``three things``.
#. A **Welcome** dialog opens over the new project and offers two ready-made use cases, *Audio
   detection* and *Image classification*. Neither fits pictures you already have: choose the
   small **Or, get started manually** link at the bottom left of the dialog, and close it.

   .. figure:: img/ei_welcome.png
       :width: 70%
       :align: center
       :alt: The Edge Impulse Welcome dialog, with the Or, get started manually link boxed in red

#. Back in **Data acquisition**, press the uploader button - the **Add existing data** button on
   the Dashboard opens the same dialog - select the folder that holds every picture, upload it
   into the **Training** category, and confirm.

**What the Studio shows**

The **Dataset** tab lists three labels - ``cup``, ``phone``, ``none`` - with fifty pictures each,
one thumbnail per picture, 320 x 240. Each picture is one sample; there is no CSV to describe and
no wizard to answer, because a JPEG file already says how wide and high it is. The labels are
what the file names became, which is why the dot mattered.

**Where the data goes**

.. code-block:: text

   card  ->  computer folder  ->  cup.0001.jpg ... cup.0050.jpg, phone..., none...
         ->  Upload data  ->  Training  ->  dataset: cup / phone / none

**Fifty is not a magic number.** The tutorial of Edge Impulse suggests fifty pictures per label,
and the number matters less than the variety inside each fifty: the same cup from above, from the
side, nearer, farther, in a different light. A model only knows what it was shown - fifty copies
of one view teach it that one view.

**The "none" label is a class of its own.** Two labels would force every picture to be a cup or a
phone, and a picture of neither would get one of the two names. The third label is what makes
"neither" an answer the model can give.

**320 x 240 is bigger than a model wants.** The camera's picture is 76,800 pixels. The next lesson
sets the impulse's input to 96 x 96 - 9,216 pixels - and the platform shrinks every picture to
that size before it trains. Both numbers are in the dataset you just made; the shrink happens in
the browser.

3. Experiment
-------------

**Vary one thing at a time.** The first two rows are on the board, the rest in the browser:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - upload one file left as ``cup_0001.jpg``
        - a fourth label appears, ``cup_0001``: the label is the file name up to the first dot,
          and the underscore does not stop it
    *   - take fifty pictures of the cup without moving it
        - the dataset looks complete, and the model in the next lessons only knows that one view
    *   - upload ten pictures into the **Testing** category
        - the dataset split shows them there; the counts of the two categories no longer match
    *   - rename a label in the Dataset tab
        - the labels breakdown moves; a sample's label is editable after upload

**Try it yourself.** No upload needed. Open the folder of pictures in a photo viewer and flip
through the fifty of one label: that is the whole dataset - every change of angle is a picture the
model will see.

**Further exercise.** Photograph a fourth thing - a book, a key - fifty times and upload them. It
joins the dataset as a fourth label, and the next lesson trains on it without any change to the
impulse.

4. Troubleshooting
------------------

**``card not mounted - FAT32? seated? expansion board switched on?`` appears.**

* **Cause:** the expansion board is switched off, or the card is not FAT32.
* **Solution:** switch it on and press RESET; the sketch prints the reason for each attempt.

**``no camera - is it seated?`` appears.**

* **Cause:** the camera module has no power or its cable is not fully in.
* **Solution:** check that the expansion board is switched on, then press RESET; the camera's
  cable sits in its socket with a visible gap closed.

**Every picture is dark, or one label looks like another.**

* **Cause:** the light is behind the objects, or the two objects look alike from the camera's
  place.
* **Solution:** put the light on the objects, in front of them; choose two things with different
  shapes or colours and photograph them against the same background.

**The upload finishes, but the dataset stays empty.**

* **Cause:** the pictures were uploaded into the wrong project, or the file dialog pointed at a
  folder with no files in it.
* **Solution:** check the project name at the top of the page, and that the folder holds the
  ``.jpg`` files.

**Each picture arrived with a label like ``cup_0001``.**

* **Cause:** the file name was uploaded with an underscore. The label runs to the first dot; the
  underscore is part of a label.
* **Solution:** rename the file to ``cup.0001.jpg``, upload it again, then delete the wrong
  sample.

5. Summary
----------

The pictures are now a dataset on a training platform:

* a dataset is the pictures plus their labels; Edge Impulse takes the label from the file name
* fifty pictures per label, varied inside each label, and a class for "none"
* a 320 x 240 picture is bigger than the 96 x 96 input the next lesson sets

Next the project gets an impulse: an image input, a processing block and a learning block, chosen
and trained in the browser.
