.. include:: /index.rst
   :start-after: start_hello_message
   :end-before: end_hello_message

05 Internet Weather Station
===========================

*You will make the board fetch the real weather for your city and print temperature,
humidity, pressure and wind on the Serial Monitor.*

In this lesson, you will build:

* register for a free weather service and use its key without committing it
* read a JSON answer by field name, and know that temperature arrives in kelvin
* send the request over plain HTTP and see what that exposes

1. Setup
--------

**What You Need**

.. list-table::
    :widths: 30 20
    :header-rows: 1

    *   - COMPONENT
        - PURCHASE LINK

    *   - Arduino Nano ESP32
        - \-
    *   - Nano ESP32 Expansion Board
        - \-

**Software Requirements**

Install **ArduinoJson** from *Tools → Manage Libraries* — it turns the answer into
named fields instead of a long string.

You also need a free OpenWeatherMap account. This is the first lesson in the book that
needs one, so the steps are worth doing slowly.

**Registering for an API key**

#. Visit `OpenWeather <https://openweathermap.org/>`_ and log in, or create an account.

   .. image:: img/06_owm_1.png

#. Open the API page from the navigation bar.

   .. image:: img/06_owm_2.png

#. Find **Current Weather Data** and click Subscribe.

   .. image:: img/06_owm_3.png

#. Under **Current weather and forecasts collection**, subscribe to the appropriate
   service. The **Free** plan is enough for this lesson.

   .. image:: img/06_owm_4.png

#. Copy the key from the **API keys** page, and paste it into ``API_KEY`` in the sketch.

   .. image:: img/06_owm_5.png

A brand-new key can take up to two hours before it answers. A ``401`` in the first
hour is normal, not a mistake in your code.

**Wiring**

No wiring. The board needs the same 2.4 GHz network as the previous lessons, and a
city name that the service recognises.

2. Code
-------

Open the sketch of this lesson, ``nanoesp32code/04_iot/05_internet_weather_station/05_internet_weather_station.ino``,
and upload it.

**Four values to edit before you upload**

Open the sketch and change these four lines at the top. Nothing else needs editing.

.. list-table::
    :widths: 26 22 52
    :header-rows: 1

    *   - Constant
        - Ships as
        - What to put there
    *   - ``WIFI_SSID``
        - ``your-ssid``
        - the name of your **2.4 GHz** network
    *   - ``WIFI_PASSWORD``
        - ``your-password``
        - that network's password
    *   - ``API_KEY``
        - ``your-openweathermap-key``
        - the key from the *API keys* page, after subscribing to the free plan
    *   - ``LOCATION``
        - ``Shanghai``
        - the city you want, spelled the way the website spells it

Put the placeholders back in any version you share or commit: a real key in a
repository is a key you have given away.

**The request is just an address.** Everything the service needs is in the URL: the
city, the key, and which endpoint to use. There is no login handshake and no token in
a header:

.. code:: cpp

   String url = "http://api.openweathermap.org/data/2.5/weather?q=";
   url += LOCATION;
   url += "&APPID=";
   url += API_KEY;

**Temperature arrives in kelvin.** The service answers in SI units unless the URL asks
otherwise, so ``main.temp`` is around 295 for a pleasant day. Subtract 273.15 before
printing Celsius — forgetting this is the classic "my city is 295 degrees" bug:

.. code:: cpp

   float kelvin = doc["main"]["temp"];
   float celsius = kelvin - 273.15;

**JSON is a lookup, not parsing.** Each field has a name, and the answer nests those
names. ``weather`` is a list, so its first entry is ``[0]``; everything else hangs
directly under ``main`` and ``wind``:

.. code:: cpp

   const char *sky = doc["weather"][0]["main"];      // "Rain", "Clear", ...
   int humidity   = doc["main"]["humidity"];
   float pressure = doc["main"]["pressure"];         // in hPa
   float wind     = doc["wind"]["speed"];

**One request per minute is polite.** The free plan allows far more, but there is no
reason to ask more often: weather does not change that fast, and a loop that hammers a
public service is the reason free tiers disappear.

**About the missing padlock.** This endpoint answers over plain HTTP on port 80, so no
certificate is needed and the sketch stays simple. The price is that the key travels
unencrypted. For a free weather reading that is an acceptable trade; for anything
private or paid it is not, and that is when you move to HTTPS.

.. literalinclude:: ../_code/04_iot/05_internet_weather_station/05_internet_weather_station.ino
   :language: cpp
   :linenos:

3. Experiment
-------------

**Make it yours.** One thing at a time, then upload again.

.. list-table::
    :widths: 45 55
    :header-rows: 1

    *   - Change this
        - What you will see
    *   - open the same URL in your browser
        - the browser shows the JSON the sketch is parsing
    *   - change the city in the request
        - the name and temperature change: the location is a URL parameter
    *   - watch the Serial Monitor over a few minutes
        - the temperature barely moves: weather changes slowly, requests do not
    *   - block the request (wrong city)
        - the sketch prints an error and keeps running: a failed request is not a crash


.. list-table::
    :widths: 40 60
    :header-rows: 1

    *   - Try this
        - What to watch for
    *   - run it once
        - one line with the city, the sky, temperature, humidity, pressure and wind
    *   - change ``LOCATION`` to another city
        - the values change within a minute; the code does not
    *   - compare the temperature with your phone's weather app
        - they differ by a degree or two, because a city is not one point
    *   - break the key on purpose, one character
        - ``request failed, HTTP 401`` — and the sketch keeps running

**Challenge.** Add a "feels like" number. The current-weather endpoint has no such
field, so you have to compute it from temperature, humidity and wind — or switch the
URL to the forecast endpoint and see what extra fields appear.

4. Troubleshooting
------------------

**``request failed, HTTP 401``.**
 * *Cause:* the key is wrong, or it is new and not active yet.
 * *Solution:* copy it again from the API keys page, and wait up to two hours. A
   subscribed but brand-new key answers nothing before that.

**``request failed, HTTP 404``.**
 * *Cause:* the city name is not recognised.
 * *Solution:* use the spelling the website shows, or pass a country code as well:
   ``q=Shanghai,CN``.

**The answer is not JSON.**
 * *Cause:* the service returned an error page, or the request was truncated.
 * *Solution:* print ``http.getString()`` once before parsing; the text usually says
   exactly what is wrong with the key or the city.

5. Summary
----------

* A key is a password for a service: keep it out of shared versions of the sketch.
* JSON turns an answer into fields, and the units are part of the contract — kelvin
   here, Celsius only after you convert.
* Plain HTTP is a deliberate trade: simpler code, weaker privacy. Know which one you
   are choosing.

Next the board stops asking and starts answering: it becomes a small web server that a
phone on the same network can open.
