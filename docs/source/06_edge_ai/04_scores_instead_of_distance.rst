.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

.. _scores_instead_of_distance:

04 Scores Instead of Distance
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

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32 + Nano ESP32 Camera Extension Board
        - \-
    *   - the microSD card with ``model.csv`` from the previous lesson
        - \-

No sensor is read in this lesson: the four test windows are written into the sketch. The panel
and the camera are on the expansion board but are not used.

**Software Requirements**

Nothing to install: the sketch uses no library beyond the board package, and the card is mounted
by the ``card_setup.h`` that ships in the sketch folder. The board package and pin-numbering
setting are on :doc:`/get_start/first_run`.

**Wiring**

No wiring: the sketch reads the model file and the test windows are constants. Insert the card
**label up**; nothing else is connected.

2. Code
-------

#. Open the sketch: **File > Open**, then
   ``06_edge_ai/04_scores_instead_of_distance/04_scores_instead_of_distance.ino`` in the code you
   downloaded.
#. Insert the card with ``model.csv``, **label up**.
#. Switch the expansion board **off**, upload, switch it **on** again, then press **RESET**.
#. Open the **Serial Monitor** at **115200 baud**.
#. Read the weight table, then the four windows. Press **RESET** to see the same output again:
   nothing here changes between runs.

**Expected result**

.. code-block:: text

   Scores Instead of Distance
   card mounted at 400 kHz

   the network, as weights:
   label          w1(mean)   w2(swing)        bias
   still          0.0048      0.0001      -5.716
   wave           0.0047      0.0034      -7.683
   cover          0.0019      0.0001      -0.955

   Now give it a few made up windows and watch the scores.
   There is no training and no data reading here - only six numbers.

   mean 2400 swing   45  (still)
      still       78.6%
      wave        10.8%
      cover       10.6%
      -> still

   mean 2365 swing 1246  (wave)
      still       11.9%
      wave        86.4%
      cover        1.7%
      -> wave

   mean  980 swing   40  (cover)
      still       11.7%
      wave         1.7%
      cover       86.5%
      -> cover

   mean 1700 swing  600  (between wave and cover - it should hesitate)
      still       34.9%
      wave        31.5%
      cover       33.7%
      -> still

   Compare with the previous lesson: same labels, same centres,
   but now every answer comes with a number that says how sure it is.

The weight table comes from the ``model.csv`` of the previous lesson; the four windows and all the
percentages are illustrative and change when your recordings change. The important part is the
last window: the distances are close, so the answer is split between labels instead of being a
clean, single word.

.. literalinclude:: ../_code/06_edge_ai/04_scores_instead_of_distance/04_scores_instead_of_distance.ino
   :language: cpp
   :linenos:

**Program flow**

.. code-block:: text

   power on  ->  setup():  serial at 115200 baud, wait 3 s, print the title,
                           card mount -> failed: "card not mounted..." and stop,
                           loadModel() -> missing: "no model.csv - ...", stop,
                           compute w1, w2 and bias for each centre from the two spreads,
                           print the weight table,
                           for each of the four test windows:
                             forward(mean, swing) -> score, highest, softmax,
                             print each label's percentage and the winner,
                           print the comparison line
   loop      ->  nothing

**A layer is a weighted sum plus a bias.** Nothing else happens inside a neuron:

.. code-block:: cpp

   for (uint8_t g = 0; g < groupCount; g++) {
     score[g] = groups[g].w1 * mean + groups[g].w2 * swing + groups[g].b;
     if (score[g] > highest) highest = score[g];
   }

**The weights are computed, not learned.** Each centre becomes a weight on ``mean``, a weight on
``swing`` and a bias. The two spreads are squared in the formula, because the score has to be
proportional to the negative squared distance:

.. code-block:: cpp

   float s2m = spreadMean  * spreadMean;
   float s2s = spreadSwing * spreadSwing;
   for (uint8_t g = 0; g < groupCount; g++) {
     groups[g].w1 = groups[g].mean  / s2m;
     groups[g].w2 = groups[g].swing / s2s;
     groups[g].b  = -0.5f * (groups[g].mean * groups[g].mean / s2m +
                             groups[g].swing * groups[g].swing / s2s);
   }

**Softmax turns the scores into percentages.** The largest score is subtracted before ``expf``:
it cancels in the division and keeps the exponential from overflowing:

.. code-block:: cpp

   float total = 0;
   for (uint8_t g = 0; g < groupCount; g++) {
     probability[g] = expf(score[g] - highest);
     total += probability[g];
   }
   for (uint8_t g = 0; g < groupCount; g++) probability[g] /= total;

.. figure:: img/softmax.png
   :width: 100%
   :align: center
   :alt: Three softmax scores becoming percentages that add up to 100 percent

   Illustrative: the wave window and the three percentages it produces.

.. note::

   **Going deeper — only if you are curious.** With ``w = centre / spread²`` and
   ``b = -|centre|² / (2 spread²)``, the score differs from minus half the squared distance only
   by a term that is the same for every label - so the largest score is the nearest centre. That is
   why this network and the previous lesson are the same classifier. A real network **learns**
   those six numbers from thousands of examples;
   everything after them - the sums, the softmax, the answer - is identical. That is why the
   exercise of computing them by hand is worth an hour.

3. Experiment
-------------

**Vary one thing at a time.** Press RESET after each change and compare the output with the
weight table:

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - compare the last test window with the previous lesson
        - the distance rule picks one word; the softmax shows the same window split
          between the labels
    *   - add a fourth test window of your own
        - the three percentages always add to 100, whatever you feed it
    *   - change one label's centre in ``model.csv`` by 1000, then press RESET
        - the weight table and the percentages for that label change; the model is the file
    *   - add ``groups[0].w1 *= 10;`` after the weight loop
        - that label wins almost everything: a network is only its weights
    *   - remove ``- highest`` before ``expf``
        - with a model whose scores are large enough, the percentages become ``nan``;
          the subtraction is the overflow guard

**Try it yourself.** No upload needed. Take the printed weights and compute the score of the
"between" window by hand: multiply each label's weights by ``mean`` and ``swing``, add the bias,
then apply the softmax with a calculator. Compare the three percentages with the monitor.

**Further exercise.** Add a fourth label to the recordings from the start of the chapter, retrain
in the previous lesson, and run this sketch again. The weight table grows from six numbers to
eight; the sums and the softmax do not change.

4. Troubleshooting
------------------

**no model.csv - run the lesson that writes it first**

* **Cause:** the card has no ``model.csv``, or it is not in the root of the card.
* **Solution:** run the classifier lesson once to write it, then press RESET. The file must be
  named exactly ``model.csv``.

**nan appears in the percentages**

* **Cause:** the scores are large enough for ``expf`` to overflow - usually a spread in
  ``model.csv`` is zero, or the ``- highest`` guard was removed.
* **Solution:** delete ``model.csv``, retrain in the previous lesson, and restore the ``- highest``
  subtraction. The spread floor in ``train()`` normally keeps the scores small.

**The sketch stops after card mounted at 400 kHz and prints no weights**

* **Cause:** ``model.csv`` exists but its rows cannot be parsed, so ``loadModel()`` returns false
  and the sketch waits silently.
* **Solution:** open the file in a text editor and compare it with the six-column example in the
  previous lesson; delete it and retrain if it is damaged.

**The "between" window still prints a label.**

* **Cause:** that is the sketch: it always prints the winner, even when the winner has only about a
  third of the probability.
* **Solution:** read the percentages, not only the arrow. A winner at 35 percent is a much weaker
  answer than a winner at 90 percent.

5. Summary
----------

You have run a neural network, and it fit on one screen:

* a layer is a weighted sum; a softmax turns sums into percentages
* these particular weights were computed from the centres, so the answers match the distance
  rule
* real training learns the weights - the arithmetic afterwards is the same

Next the votes and the light: four agreeing answers before the board acts on one.
