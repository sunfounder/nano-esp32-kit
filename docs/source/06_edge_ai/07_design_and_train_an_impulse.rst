.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _design_and_train_an_impulse:

07 Design and Train an Impulse
==============================

*You will choose the image input, a processing block and a learning block in the browser, train
the classifier on your pictures, and read how often it is right.*

.. note::

   **Draft skeleton.** The sections and what each one will say are set out here. The prose, the
   screenshots and the real numbers are filled in once the Edge Impulse Studio screens have been
   walked through.

**What is new here.** The previous lesson put a labelled dataset in the browser. This one turns
the dataset into a model: an impulse is three choices - the input size, a processing block that
turns a picture into features, and a learning block that learns from those features - followed by
a training run and a test.

In this lesson, you will build:

* an impulse whose image input is 96 x 96
* a processing block that reads the pictures and a learning block that learns from them
* a training run, and the accuracy and confusion matrix that say how it did

1. Setup
--------

**What You Need**

* the Edge Impulse project from the previous lesson, with its dataset of three labels
* a browser

**Software Requirements**

Nothing to install. Everything in this lesson happens in the browser.

**Running the project**

#. Open the project, then **Create impulse**.
#. Set the image width and image height to **96**, as the platform's image classification tutorial
   does.
#. Add the **Images** processing block and the **Transfer Learning (Images)** learning block.
#. Open each block in turn and use the buttons on it to process and train.

**Expected result**

The training run ends with an accuracy figure and a confusion matrix for the three labels; the
numbers are your dataset's and are written into the page after the walkthrough.

2. Code
-------

No sketch in this lesson: the impulse is built, trained and tested in the browser.

**Program flow**

.. code-block:: text

   dataset  ->  impulse:  96 x 96 image input  ->  Images block  ->  learning block
            ->  train, read the accuracy  ->  model testing on the held-out pictures

**One impulse is three blocks.** *To be written.*

**Images turns a picture into features.** *To be written.*

**Transfer learning starts from a model that already knows pictures.** *To be written.*

**The confusion matrix shows which pair is mixed up.** *To be written.*

**Model testing is the held-out set.** *To be written.*

3. Experiment
-------------

**Vary one thing at a time.** *To be written - the rows will be the epoch count, grayscale in the
Images block, and the input size, each with the accuracy it moves.*

**Try it yourself.** *To be written.*

**Further exercise.** *To be written.*

4. Troubleshooting
------------------

*To be written - the literal messages the Studio shows when a block is not processed, when the
dataset is not split, and when training is too short.*

5. Summary
----------

*To be written - the impulse in three blocks, the accuracy as a check on the data, and the
download that the next lesson installs.*
