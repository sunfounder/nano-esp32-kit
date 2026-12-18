.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _photo_album:

05 Photo Album
==============

*You will turn the board into a photo frame: it finds the pictures on the card, shows the
first one, and the BOOT button turns the page.*

**What is new here.** So far the card was written to. Now it is read: a directory is listed, one
file is chosen, and a picture saved earlier in this chapter is drawn on the panel. The camera is
not used here; the photos are already on the card.

In this lesson, you will build:

* collect the picture names on the card into a small table
* show one photo, with a header that says which one and how many there are
* page through them, wrapping around at the end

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
    *   - the 2.4-inch TFT panel, already mounted on that board
        - \-
    *   - a microSD card, FAT32, holding JPEG photos in its root
        - \-

The photos can come from the earlier camera lessons or from a computer. The camera itself is not
used in this lesson.

**Software Requirements**

Install **SunFounder Nano ESP32 Extension** from **Tools > Manage Libraries**. It brings
**Adafruit GFX Library**, **Adafruit ST7735 and ST7789 Library** and **esp_new_jpeg** with it, so
there is nothing else to fetch: the library drives the panel, reads the card and decodes the
JPEGs. The board package and the pin-numbering setting are on :doc:`/get_start/first_run`;
:doc:`/get_start/libraries` lists every library the course uses.

**Wiring**

No wiring: the card slot and the panel are part of the expansion board. Insert the card
**label up**; the board mounts it at ``/sdcard``.

2. Code
-------

#. Put a few JPEG photos in the **root** of a FAT32 microSD card.
#. Open the sketch: **File > Open**, then
   ``05_camera/05_photo_album/05_photo_album.ino`` in the code you downloaded.
#. Insert the card in the card slot.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Press **BOOT** to turn the page.

**Expected result**

.. code-block:: text

   Photo Album
   4 photos on the card

The panel shows a blue header, ``1 of 4``, and the first photo fitted below it. Each press of
**BOOT** clears the photo area, redraws the header with the next number, and draws the next
photo; from the last one it wraps back to ``1 of 4``. The count is the number of names in the
card's root ending in ``.jpg``, and the order is the card's directory order, not alphabetical
order, so which photo is first can differ from card to card.

The panel says what went wrong when the card is not right: a card that fails to mount makes the
panel show ``no card`` in red, while a mounted card with no JPEG in its root prints
``0 photos on the card`` and shows ``no photos`` in the header.

.. literalinclude:: ../_code/05_camera/05_photo_album/05_photo_album.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           panel in landscape 320 x 240, BOOT as an input with pull-up,
                           card mount -> failed: "no card" on the panel, stop
                           list /sdcard for .jpg names (up to 40), print the count,
                           draw the blue header, draw files[0]
   loop      ->  no photos? wait 0.5 s and return
             ->  read BOOT; a LOW edge?
                     shown = (shown + 1) % fileCount; clear the photo area;
                     draw the header; read files[shown] and draw it
                     failure: "cannot read this file" in red
             ->  remember the reading, wait 30 ms

**The card is read once, at start-up.** ``opendir`` and ``readdir`` turn a directory into a list of
names; ``collectFiles`` keeps the ones that pass the extension test:

.. code-block:: cpp

   const char *name = entry->d_name;
   size_t len = strlen(name);
   if (len < 4) continue;
   bool jpg = (name[len - 4] == '.') &&
              (name[len - 3] == 'j' || name[len - 3] == 'J') &&
              (name[len - 2] == 'p' || name[len - 2] == 'P') &&
              (name[len - 1] == 'g' || name[len - 1] == 'G');
   if (!jpg) continue;

The directory opened is ``/sdcard``, the card's mount point. The extension test accepts both cases
because the names may have been written by a computer as well as by the camera lessons. The name is
copied into a fixed table of up to 40 entries, and the loop stops adding names when the table is
full. The list is built once: a photo copied onto the card while the board is running appears only
after the next RESET.
The album does not sort the names - the order is whatever the card's directory returns - and it
does not go into subfolders.

**A file is checked, read into memory, then decoded.** The name is turned back into a full path
and opened; a file that cannot be opened is refused at once. A JPEG is compressed, so its size is
not known in advance: the sketch asks the file for its size and refuses anything empty or larger
than 300000 bytes:

.. code-block:: cpp

   fseek(file, 0, SEEK_END);
   long size = ftell(file);
   fseek(file, 0, SEEK_SET);
   if (size <= 0 || size > 300000) {
     ext.sd.close(file);
     return false;
   }

The bytes are then allocated in PSRAM with ``ps_malloc``, read, and the file is closed. The decode
and the drawing are one call into the library, which fits the picture into the rectangle below
the header and keeps its aspect ratio:

.. code-block:: cpp

   bool ok = false;
   if (got == (size_t)size) {
     ok = ext.display.drawJpegFit(jpeg, (size_t)size, 0, 40, 320, 200);
   }
   free(jpeg);
   return ok;

``0, 40`` is the top left corner of the photo area, just under the 36 px header; ``320, 200`` is
its size. The JPEG buffer is freed on every path. ``drawJpegFit`` returns false when the bytes are
not a decodable JPEG, which is the failure the loop reports.

**The header is a blue bar and a counter.** One function draws both the bar and the text, and is
called before every photo and after every page change:

.. code-block:: cpp

   ext.display.fillRect(0, 0, 320, 36, ST77XX_BLUE);
   ext.display.setTextSize(2);
   ext.display.setTextColor(ST77XX_WHITE, ST77XX_BLUE);
   ext.display.setCursor(8, 8);
   if (fileCount == 0) {
     ext.display.print("no photos");
   } else {
     ext.display.printf("%d of %d", shown + 1, fileCount);
   }

The positional numbers in the sketch are the panel in landscape: 320 wide, the bar 36 px tall, the
photo area starting at y = 40 and 200 px tall. The clear in the loop starts at y = 36, so the bar
itself is untouched; the header is still redrawn on every change, because its text is the counter.

**Paging is a counter with a wrap.** ``shown`` is the index of the photo on the screen. The whole
navigation model is one modulo on a BOOT press:

.. code-block:: cpp

   shown = (shown + 1) % fileCount;      // wrap around at the last photo
   ext.display.fillRect(0, 36, 320, 204, ST77XX_BLACK);
   showHeader();
   if (!showFile(files[shown])) {
     ext.display.setTextSize(2);
     ext.display.setTextColor(ST77XX_RED, ST77XX_BLACK);
     ext.display.setCursor(10, 90);
     ext.display.print("cannot read this file");
   }

``% fileCount`` makes the last photo go back to index 0. Only the photo area below the header is
cleared, not the whole screen, and the header is redrawn from ``shown + 1``. The startup code draws
``files[0]`` before the loop, so the album has a picture before any button is pressed. A file that
will not decode shows the red line in place of the photo; the next press moves on.

3. Experiment
-------------

**Vary one thing at a time.** Upload after each change, then press BOOT and watch the panel and the
Serial Monitor:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - press BOOT a few times
        - the header counts up, and from the last photo it wraps back to ``1 of 4``
    *   - read the monitor at start-up
        - it prints N photos on the card - the number of ``.jpg`` names the table holds
    *   - copy an extra JPEG onto the card and press RESET
        - the count goes up by one and the new picture joins the rotation
    *   - add a file that is not a photo, for example a ``.txt``
        - the count does not change: the last four letters are the only test
    *   - rename a photo to uppercase ``.JPG`` and press RESET
        - it is still listed: the test accepts both cases
    *   - put more than 40 JPEGs in the root
        - the monitor counts 40, the table is full, and the rest are not reachable
    *   - take the card out and press RESET
        - the panel shows ``no card`` in red and the monitor prints only the title
    *   - put a JPEG in a subfolder and press RESET
        - the count does not include it: the album reads the root only

**Try it yourself.** No upload needed. Put the card in a computer and count the files whose names
end in ``.jpg`` or ``.JPG`` in its root; that number is what the monitor prints. Subfolders and
other extensions are not included. Then rename one photo to end in ``.png`` and press RESET: the
count is one lower, because the album looks only at the last four characters.

**Further exercise.** Draw a thumbnail grid of four photos instead of one, and let the button zoom
into the selected one. The table of names and the paging already exist; only the drawing changes.
A smaller exercise is to sort ``files[]`` after ``collectFiles()``, so the album always starts
with the same name whatever order the card's directory returns.

4. Troubleshooting
------------------

**``0 photos on the card`` appears.**

* **Cause:** the card's root holds no name ending in ``.jpg``/``.JPG`` - the photos are in a
  subfolder, have another extension, or the card is empty.
* **Solution:** put the JPEGs in the root and check the extension. The panel header says
  ``no photos`` for the same reason.

**``no card`` appears on the panel.**

* **Cause:** no card in the slot, the card is not FAT32, or the expansion board is switched off -
  the card is unpowered then.
* **Solution:** insert a FAT32 card label up, switch the board on, and press RESET. In this case
  the monitor prints only ``Photo Album``: the mount failed before the listing ran.

**``cannot read this file`` appears under the header.**

* **Cause:** the file is truncated, larger than 300000 bytes, or only ends in ``.jpg`` without
  being a JPEG.
* **Solution:** delete it from the card, or rename it so the album ignores it, and press RESET.
  The other photos still work; the next press moves past the bad one.

**``could not open the card directory`` appears.**

* **Cause:** the card is mounted but its root directory cannot be opened, which points at the
  card's filesystem rather than the sketch.
* **Solution:** copy the photos off, format the card FAT32, copy them back, and press RESET.

**A photo you know is on the card is missing from the album.**

* **Cause:** its name does not end in ``.jpg``/``.JPG``, it is in a subfolder, or the root holds
  more than 40 JPEGs.
* **Solution:** check the extension and the root; raise ``MAX_FILES`` only if you really need
  more than 40 names, since the table takes its first dimension from it.

5. Summary
----------

You can now turn the card into something you can browse:

* ``opendir`` and ``readdir`` turn the root of ``/sdcard`` into a list of names; the extension is
  the only test, and the list is built once at start-up
* a JPEG on the card is read into memory and decoded by the same extension library that handles
  the camera's frames
* paging is a counter with a wrap; the header reads the counter and the count
* the album does not sort and does not search subfolders - those are the card's order and the
  root's rules

Next the board stops showing the photos and starts sending them over the network.
