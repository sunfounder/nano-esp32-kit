.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _design_and_train_an_impulse:

07 Design and Train an Impulse
==============================

*You will choose the image input, a processing block and a learning block in the browser, train
the classifier on your pictures, and read how often it is right.*

.. note::

   **About the numbers and the pictures.** The accuracy and confusion matrix shown here are
   illustrative; yours will differ. The diagrams in this lesson are schematic, not screenshots, so
   the steps do not depend on the current Studio theme.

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

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - the Edge Impulse project from the previous lesson, with its dataset of three labels
        - \-
    *   - a browser
        - \-
    *   - a computer with the project open
        - \-

The board and the camera are not needed in this lesson; everything happens in the browser.

**Software Requirements**

Nothing to install. Everything in this lesson happens in the browser, using the project you
already have from the previous lesson.

**Wiring**

No hardware: the board can stay unplugged. The pictures are already in the project.

2. Code
-------

No sketch in this lesson: the impulse is built, trained and tested in the browser.

#. Open the project and choose **Create impulse**.
#. Set the **Image width** and **Image height** to **96**.
#. Add the **Images** processing block and the **Transfer Learning (Images)** learning block, then
   press **Save impulse**.
#. Open the **Images** block, check its colour depth, and press its **Generate features** button.
   The block turns every picture into the features the model will see.
#. Open the **Transfer Learning (Images)** block, set the training cycles, and press
   **Start training**.
#. Read the **Accuracy** and the **Confusion matrix** when the run ends.
#. Look at the **Testing** category in **Data acquisition**. If it is empty, move or upload a few
   pictures per label there, then open **Model testing** and press **Classify all** to read the
   held-out accuracy.

**Expected result**

The training panel ends with a percentage and a three-by-three confusion matrix, and Model testing
adds its own. The figures below are illustrative - the numbers come from your pictures, the split
and the training settings:

.. code-block:: text

   Training accuracy: 95.8%
   Confusion matrix (rows: true label, columns: predicted)
               cup   phone   none
   cup           8      0      0
   phone         0      7      1
   none          0      0      8

   Model testing accuracy: 93.3%
   Confusion matrix (rows: true label, columns: predicted)
               cup   phone   none
   cup           9      1      0
   phone         0      9      1
   none          0      0     10

The training accuracy is computed on the validation part of the Training set. Model testing uses
the held-out Testing pictures, which the training run never saw; that is the number to trust.

**Program flow**

.. code-block:: text

   dataset  ->  impulse:  96 x 96 image input
            ->  Images:     every picture becomes features
            ->  Transfer Learning: the features are fitted to cup / phone / none
            ->  training:  accuracy and confusion matrix
            ->  model testing on the Testing pictures

.. figure:: img/impulse.png
   :width: 100%
   :align: center
   :alt: An impulse with an image input, an Images processing block, a Transfer Learning learning block and an output for three labels

   Illustrative: the three blocks of the impulse.

**One impulse is three blocks.** The image input says how large each picture is. The processing
block says what to compute from the picture. The learning block takes those features and fits the
three labels. A change to any of the three changes the model; that is why the input size and the
colour depth are chosen before the training run.

**Images turns a picture into features.** The picture in the dataset is 320 x 240. The input is
96 x 96, so the block first shrinks the picture to that size, then converts its colour and computes
the features. The model never sees the original 320 x 240 JPEG: it sees the output of this block.
That is also why changing the colour depth changes what the model can use.

**Transfer learning starts from a model that already knows pictures.** The learning block begins
from a network trained on a large set of images and fits its last layers to your three classes.
It does not need thousands of pictures per class. The training cycles are the number of passes
over the data; more passes can fit the training pictures more closely, but the held-out testing
pictures are the check.

**The confusion matrix shows which pair is mixed up.** The rows are the true labels and the columns
are the predictions. A perfect run has every number on the diagonal. An off-diagonal number is a
pair the model confuses - for example a cup predicted as a phone - and that pair tells you which
pictures to add or vary.

**Model testing is the held-out set.** The accuracy during training is measured on a validation
part of the Training set. Model testing runs the finished model on the Testing pictures, which it
has never seen; it is the honest number. A high training accuracy with a low testing accuracy means
the model learned the particular pictures, not the objects.

3. Experiment
-------------

**Vary one thing at a time.** Change one setting, press **Generate features** or **Start training**
as needed, and compare the training and testing accuracy:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - training cycles ``20`` → ``50``
        - the training accuracy usually rises; watch whether the testing accuracy follows or
          stops improving
    *   - set the Images block to grayscale
        - fewer features and a faster run; colour differences between the two objects are lost
    *   - halve the input size ``96`` → ``48``, then generate features and retrain
        - a faster, smaller model, with less detail to tell the two objects apart
    *   - add more varied pictures of the class with the most off-diagonal mistakes
        - the confusion matrix moves toward the diagonal; the data is the lever

**Try it yourself.** No training needed. Open the **Model testing** tab and look at the pictures
the model got wrong. Compare them with the training pictures of the same label: usually the wrong
picture is turned, darker, partly covered, or from a different distance.

**Further exercise.** Add a fourth thing - a book or a key - to the dataset as in the previous
lesson's exercise, then train again. The output grows from three labels to four; check whether the
new label is confused with one of the old ones.

4. Troubleshooting
------------------

**The training button is disabled.**

* **Cause:** the Images block has not been processed, so the learning block has no features to
  fit.
* **Solution:** open the **Images** block and press **Generate features** first. If you changed the
  input size or colour depth, generate the features again before training.

**The Testing category is empty.**

* **Cause:** every picture was uploaded into the Training category, so there are no held-out
  pictures for Model testing.
* **Solution:** move or upload a few pictures per label into **Testing**, then open **Model
  testing** and press **Classify all**.

**Training accuracy is high but model testing is low.**

* **Cause:** the model learned the particular training pictures; the objects in the Testing set are
  too different from them.
* **Solution:** add variety to the training pictures - angle, distance, light - or reduce the
  training cycles so the model fits less tightly.

**The confusion matrix has a large off-diagonal number.**

* **Cause:** two labels look alike at the input size or in the light you used.
* **Solution:** compare the pictures of the confused pair; add pictures that show the difference,
  and make sure both are photographed against the same background.

**The accuracy is low on every label.**

* **Cause:** the dataset is small or the training run is too short; an Image classification model
  cannot learn a label it has only seen a handful of times.
* **Solution:** collect more varied pictures per label and check the split; then increase the
  training cycles.

5. Summary
----------

The dataset now has a trained model behind it:

* an impulse is an input, a processing block and a learning block
* the Images block turns pictures into features; the Transfer Learning block fits the classes
* the confusion matrix shows which pair is confused, and Model testing gives the honest accuracy
* the next step is to download the model as a library the board can run

Next the trained model leaves the browser, as an Arduino library that takes a camera frame and
returns the three scores.
