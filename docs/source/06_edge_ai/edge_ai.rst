.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

Chapter 6: Data & Edge AI
=========================

*For five chapters the board has been reporting what it measures. In this one it starts to
decide.*

**The question this chapter answers.** You have seen the board print a number, draw a graph and
send a picture. None of that is a judgement. A light sensor tells you "it is bright"; it cannot tell
you *how* the light changed. By the end of this chapter the board will watch its own light reading
for three seconds and say **still**, **wave** or **cover** - and turn a light on because of it. The
first seven lessons keep all of it on the board: nothing to sign up for. The last ones switch to
the camera - fifty pictures of each of three things - and take them to Edge Impulse Studio, where a
browser trains the image model and the result still runs on the board.

**The idea, in one sentence.** A movement is a shape in one number over time. Record enough
shapes, label them, and you can compare a new shape with the ones you already know. That is
machine learning at this size - the model is a handful of numbers, and you compute it yourself
before you ever load a library.

**What you will build, in order**

* record three seconds of the light sensor to the card as a plain CSV file
* read it back and turn each recording into four numbers - a **feature row**
* write a classifier in thirty lines, and watch it name a gesture it has never seen
* save that classifier to the card, reload it, and confirm the file **is** the model
* let it recognise movement live, with a confidence value you can watch
* run the same feature row through a small **neural network** and compare the two answers
* drive a light from a gesture, with enough debouncing to be usable
* photograph three things with the camera, and hand the pictures to a training platform in a
  browser that trains an image model from them
* pick the image size and the two blocks of an impulse, and train it in the browser
* download the trained classifier as an Arduino library and run it on the board's camera

**On hardware.** One sensor, the card, and the board. The panel is not needed; the camera returns
for the last lessons, which photograph three things, and the light at the end sits on a pin you
already used in chapter 1.

**On honesty.** This chapter does not teach the mathematics of training. It teaches what a
model *is*, where its numbers come from, and what makes a prediction right or wrong - and then
it runs a real one, so you can see the difference between "a rule I wrote" and "a network that
learned". The last lessons hand pictures from the camera to Edge Impulse Studio, a platform that
trains for you, so you can see what a tool does with a dataset and what it still asks of it.

**Before you start**

#. The card from the camera chapter, still FAT32.
#. A steady hand and a flat surface: recordings have to be repeatable to be comparable.
#. Patience for one thing - you will record the same gesture a few dozen times, and later
   photograph the same three things fifty times each. That is the job. No model is better than
   its data.

.. toctree::
   :maxdepth: 1

   01_collect_data_on_the_card
   02_read_it_back
   03_recognise_by_distance
   04_the_model_is_just_numbers
   05_live_gesture_recognition
   06_scores_instead_of_distance
   07_gesture_controlled_light
   08_from_the_card_to_the_studio
   09_design_and_train_an_impulse
   10_the_classifier_you_download
