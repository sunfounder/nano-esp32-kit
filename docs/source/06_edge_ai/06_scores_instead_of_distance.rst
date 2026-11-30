.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message
06 Scores Instead of Distance
=============================

*You will replace "closest centre" with six weights and a softmax, see the probability of every
label, and find out that this smallest possible neural network gives the same answer as the
distance rule.*

**What is new here.** The distance classifier answered with a word. This lesson answers with a
number for every label, adds them up to one hundred percent, and is honest about being tiny:
one layer, six weights, no training.

In this lesson, you will build:

* a weighted sum per label - two weights and a bias each
* a softmax that turns the three sums into three percentages
* a side-by-side answer with the previous lesson, to prove they agree

1. Setup
--------

**What You Need**

* Arduino Nano ESP32 with the Nano ESP32 Camera Extension board
* the card with ``model.csv``
* **no sensor needed** - this sketch feeds made-up windows to the model

**Three steps to see it**

#. Switch the expansion board **off**, upload, switch it **on**, then press **RESET**.
#. Read the weight table it prints - six numbers.
#. Read the four test windows: three obvious gestures and one deliberately ambiguous.

You should see the obvious cases land near 100 percent, and the ambiguous one split between
two labels.

2. Code
-------

Open the sketch of this lesson,
``nanoesp32code/06_edge_ai/06_scores_instead_of_distance/06_scores_instead_of_distance.ino``,
and upload it.

**One thing to notice.** A layer is a weighted sum plus a bias. Nothing more happens inside a
neuron:

.. code:: cpp

   score[g] = groups[g].w1 * mean + groups[g].w2 * swing + groups[g].b;

**Softmax turns arbitrary numbers into percentages** that add up to one. Subtracting the
maximum first is the standard guard against overflow:

.. code:: cpp

   probability[g] = expf(score[g] - highest);
   ...
   probability[g] /= total;

.. note::

   **Going deeper — only if you are curious.** Where the weights come from is the whole trick
   of this lesson: they are **computed** from the centres, not learned. With
   ``w = centre / spread²`` and ``b = -|centre|² / (2 spread²)``, the score works out to minus
   half the squared distance - so the largest score is the nearest centre, and this network and
   the previous lesson are the same classifier. A real network **learns** those six numbers
   from thousands of examples; everything after them - the sums, the softmax, the answer - is
   identical. That is why the exercise of computing them by hand is worth an hour.

.. literalinclude:: ../_code/06_edge_ai/06_scores_instead_of_distance/06_scores_instead_of_distance.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.**

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - compare the last test window with the previous lesson
        - "between wave and cover" is the case a distance answer hides, and a softmax shows
    *   - edit one weight in the code by hand
        - that label wins everything: a network is only its weights
    *   - remove the ``- highest`` before ``expf``
        - the percentages become ``nan`` - overflow, and the reason that line exists
    *   - add a fourth test window of your own
        - the three percentages always sum to 100, whatever you feed it

**Then try a challenge.** Print the sum of the three probabilities as well. It should be
1.000000 every time; if it is not, the softmax has a bug - which is exactly how real
implementations are debugged.

4. Troubleshooting
------------------

**Percentages are all equal.**
 * *Cause:* the two spreads in ``model.csv`` are close to zero (only one recording per label),
   so every score is enormous and the softmax flattens.
 * *Solution:* record several takes per label so the spreads are meaningful.

**One label is always above 90 percent.**
 * *Cause:* that label's centre is near the middle of the data and the others are far away.
 * *Solution:* look at the weight table; if the biases differ wildly, the data does.

**The test windows print their answer immediately.**
 * *Cause:* that is the sketch - ``setup`` does everything and ``loop`` is empty.
 * *Solution:* that is the lesson: the model is a function, and a function does not need a
   loop.

**``model.csv`` cannot be read.**
 * *Cause:* written by a different sketch with a different header.
 * *Solution:* run the model lesson again to rewrite it.

5. Summary
----------

You have run a neural network, and it fit on one screen:

* a layer is a weighted sum; a softmax turns sums into percentages
* these particular weights were computed from the centres, so the answers match the distance
  rule exactly
* real training learns the weights - the arithmetic afterwards is the same

Next the votes and the light: four agreeing answers before the board acts on one.
