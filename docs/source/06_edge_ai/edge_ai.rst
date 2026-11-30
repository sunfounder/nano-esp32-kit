.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

Chapter 6: Data & Edge AI
=========================

*For five chapters the board has been reporting what it measures. In this one it starts to
decide.*

**The question this chapter answers.** You have seen the board print a number, draw a graph and
send a picture. None of that is a judgement. A motion sensor tells you "the board moved"; it
cannot tell you *how* it moved. By the end of this chapter the board will watch its own
accelerometer for three seconds and say **shake**, **tilt** or **still** - and turn a light on
because of it. All of it on the board itself: no cloud, no account, nothing to sign up for.

**The idea, in one sentence.** A movement is a shape in three numbers over time. Record enough
shapes, label them, and you can compare a new shape with the ones you already know. That is
machine learning at this size - the model is a handful of numbers, and you compute it yourself
before you ever load a library.

**What you will build, in order**

* record three seconds of movement to the card as a plain CSV file
* read it back and turn each recording into four numbers - a **feature row**
* write a classifier in thirty lines, and watch it name a gesture it has never seen
* save that classifier to the card, reload it, and confirm the file **is** the model
* let it recognise movement live, with a confidence value you can watch
* run the same feature row through a small **neural network** and compare the two answers
* drive a light from a gesture, with enough debouncing to be usable

**On hardware.** One sensor, the card, and the board. The camera and the panel are not needed;
the light at the end sits on a pin you already used in chapter 1.

**On honesty.** This chapter does not teach the mathematics of training. It teaches what a
model *is*, where its numbers come from, and what makes a prediction right or wrong - and then
it runs a real one, so you can see the difference between "a rule I wrote" and "a network that
learned".

**Before you start**

#. The card from the camera chapter, still FAT32.
#. A steady hand and a flat surface: recordings have to be repeatable to be comparable.
#. Patience for one thing - you will record the same gesture a few dozen times. That is the
   job. No model is better than its data.

.. toctree::
   :maxdepth: 1

   01_collect_data_on_the_card
   02_read_it_back
   03_recognise_by_distance
   04_the_model_is_just_numbers
   05_live_gesture_recognition
   06_scores_instead_of_distance
   07_gesture_controlled_light
