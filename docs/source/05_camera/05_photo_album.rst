.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
05 Photo Album
==============

*You will turn the board into a photo frame: it finds the pictures on the card, shows the
first one, and the BOOT button turns the page.*

**What is new here.** So far the card was written to. Now it is read: a directory is listed,
one file is chosen, and a picture saved earlier in this chapter is drawn on the panel.

In this lesson, you will build:

* collect the picture names on the card into a small table
* show one photo, with a header that says which one and how many there are
* page through them, wrapping around at the end

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the 2.4 inch TFT panel that plugs into it
* the micro SD card that already holds photos from the previous lessons

**Three steps to see it**

#. Install **SunFounder Nano ESP32 Extension** from the Library Manager - it brings in
   **Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg**.
#. Board: **Arduino Nano ESP32**, and **Tools → Pin Numbering → By Arduino pin**.
#. Insert the card with photos, then switch the expansion board **off**, upload, switch it
   **on**, and press **RESET**.

You should see a blue header like ``1 of 4`` and one of your photos below it.

2. Code
-------

Open the sketch of this lesson, ``05_camera/05_photo_album/05_photo_album.ino``,
and upload it.

**One thing to notice.** The card is read **once**, at start-up, into a small table of names.
Paging then costs nothing, and the order never shuffles:

.. code:: cpp

   DIR *dir = opendir("/sdcard");
   while ((entry = readdir(dir)) != nullptr && fileCount < MAX_FILES) {
     // keep the names that end in .jpg
   }
   closedir(dir);

**Paging is a counter with a wrap.** ``shown = (shown + 1) % fileCount`` is the whole
navigation model - the same tick the menu lesson used, applied to files instead of labels.

.. note::

   **Going deeper — only if you are curious.** A file from the card is drawn by the library
   decoder, which does not care where the bytes came from: ``ext.display.drawJpegFit`` fits the
   picture below the header. The extension check accepts ``.jpg`` and ``.JPG`` because the card
   may have been written by a computer as well as by this sketch.

.. literalinclude:: ../_code/05_camera/05_photo_album/05_photo_album.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - press BOOT a few times
        - the header counts up and wraps from the last photo to the first
    *   - read the Serial Monitor at start-up
        - it says how many photos were found, which is what the table holds
    *   - copy an extra photo onto the card
        - the count goes up by one and the new photo joins the rotation
    *   - add a file that is not a photo
        - it is ignored: the extension is the only rule

**Then try a challenge.** Draw a thumbnail grid of four photos instead of one, and let the
button zoom into the selected one. The table and the paging already exist; only the drawing
changes.

4. Troubleshooting
------------------

**no card on the panel.**
 * *Cause:* the expansion board is switched off, or the card is not FAT32.
 * *Solution:* switch it on. The mount retries at two clocks before giving up, so a real
   failure means the card itself.

**0 photos but the card does have photos.**
 * *Cause:* they are in a subfolder, or they are not ``.jpg``.
 * *Solution:* this album reads the root of the card only.

**cannot read this file on one photo.**
 * *Cause:* the file is truncated, or it is not really a picture.
 * *Solution:* delete it from the card and continue; the rest of the album still works.

5. Summary
----------

You can now turn the card into something you can browse:

* ``opendir`` and ``readdir`` turn the card into a list of names
* a photo on the card and a live frame are both decoded by the extension library
* paging is a counter with a wrap-around

Next the board stops keeping the photos and starts sending them over Wi-Fi.
