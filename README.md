# Vital Signs Monitor (ESP32 + ThingSpeak)

A wearable device for measuring vital signs, built as my engineering thesis at Wrocław University of Science and Technology (Faculty of Electronics, Photonics and Microsystems). An ESP32 reads two sensors, and the data is sent over WiFi to ThingSpeak, where it is visualised in real time in the browser.

![Device](docs/device.jpg)

## Features

- Measures **[PARAMETER 1, e.g. heart rate]** and **[PARAMETER 2, e.g. body temperature]** using two sensors
- Wearable form factor: the device is mounted on **[wrist / arm / finger]** with a velcro strap
- Wireless data transfer: the ESP32 sends measurements over WiFi to ThingSpeak every **[N]** seconds
- Live charts available in any web browser, no extra software needed

## Hardware

| Component | Role |
|-----------|------|
| ESP32 **[board model, e.g. DevKit V1]** | Microcontroller with built-in WiFi |
| **[Sensor 1 model]** | **[what it measures]**, interface: **[I2C / analog / 1-Wire]** |
| **[Sensor 2 model]** | **[what it measures]**, interface: **[I2C / analog / 1-Wire]** |
| Velcro strap | Mounting the device on the body |
| **[Battery / power bank, if used]** | Power supply |

### Wiring

![Schematic](docs/schematic.png)

| Sensor pin | ESP32 pin |
|------------|-----------|
| **[VCC]** | **[3V3]** |
| **[GND]** | **[GND]** |
| **[SDA / signal]** | **[GPIO ...]** |
| **[SCL]** | **[GPIO ...]** |

## Software

- Language: C++ (Arduino framework)
- Libraries: **[list, e.g. WiFi.h, ThingSpeak, sensor libraries]**
- Visualisation: [ThingSpeak](https://thingspeak.com/) channel with **[N]** fields

![ThingSpeak dashboard](docs/thingspeak.png)

## How it works

1. The ESP32 reads both sensors every **[N]** ms.
2. **[Describe any processing: averaging, filtering, peak detection, calibration.]**
3. Every **[N]** seconds the result is sent to a ThingSpeak channel over HTTP.
4. ThingSpeak stores the data and draws live charts.

## Getting started

1. Clone this repository and open `vital_signs/vital_signs.ino` in Arduino IDE.
2. Install the ESP32 board package and the libraries listed above.
3. Copy `secrets.example.h` to `secrets.h` (in the same folder) and fill in your WiFi name, WiFi password and ThingSpeak **Write API key**.
4. Select your ESP32 board and port, then upload.
5. Open the Serial Monitor (115200 baud) to check readings and the connection status.
6. Open your ThingSpeak channel to see the live charts.

## Results

**[1-3 sentences: how the measurements compared to a reference device, what worked well, what was limited, e.g. noise, motion artefacts, accuracy.]**

## Limitations

- This is an educational prototype, **not a medical device**, and its readings must not be used for diagnosis.
- **[Add your own limitations, e.g. sensitivity to movement, WiFi dependency, no battery management.]**

## Possible improvements

- **[e.g. signal filtering, a custom PCB, an enclosure, BLE instead of WiFi, data storage on the device.]**

## Author

Kacper Niedźwiecki
Engineering thesis, Wrocław University of Science and Technology, **[year]**
GitHub: **[your login]**
