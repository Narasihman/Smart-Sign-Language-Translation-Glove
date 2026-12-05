# Sign Language to Text and Voice Conversion Using Flex Sensors and Arduino Uno

## 1. Project Overview

The **Sign Language to Text and Voice Conversion System** is a wearable assistive electronics project designed to support communication for individuals with speech and hearing disabilities.

The system uses **four resistive flex sensors** mounted on a wearable glove to detect finger movements. An **Arduino Uno (ATmega328P)** reads the analog values through individual voltage divider circuits and identifies eight predefined single- and multi-finger gesture combinations using 4-bit binary logic.

Once a gesture is recognized:
- The corresponding text message is displayed in the Arduino Serial Monitor.
- The DFPlayer Mini plays the matching prerecorded voice message through a speaker.

The system uses standalone embedded hardware without requiring Wi-Fi, Bluetooth, or cloud connectivity.

## 2. Problem Statement

Communication between individuals with speech and hearing disabilities and people unfamiliar with sign language can be challenging.

Commercial assistive communication devices can be expensive or complex. This project aims to develop a low-cost embedded hardware prototype that detects predefined finger movements and converts them into readable text and audible voice messages.

## 3. Project Objectives

- Detect finger movements using four flex sensors.
- Convert resistance variations into analog voltage signals using 10 kΩ resistors.
- Read sensor values through Arduino Uno analog input pins.
- Implement individual bend and release thresholds with hysteresis.
- Use a 250 ms settling window to recognize combined finger movements.
- Decode eight predefined gestures using 4-bit binary encoding.
- Generate corresponding text and prerecorded voice output.
- Develop an affordable standalone wearable communication prototype.

## 4. Hardware Requirements

| Component | Quantity | Specification |
|---|---:|---|
| Arduino Uno | 1 | ATmega328P |
| Flex Sensors | 4 | Resistive bend sensors |
| 10 kΩ Resistors | 4 | Voltage divider circuits |
| 1 kΩ Resistor | 1 | DFPlayer RX protection |
| DFPlayer Mini | 1 | MP3 audio decoder |
| MicroSD Card | 1 | 512 MB, FAT32 |
| Mini Speaker | 1 | 3W / 8Ω |
| Breadboard | 1 | Circuit prototyping |
| Jumper Wires | As required | Hardware connections |
| Wearable Glove | 1 | Sensor mounting |

## 5. Circuit Connections

### A. Flex Sensor Connections

Each flex sensor is connected with a separate 10 kΩ resistor to form a voltage divider.

**Voltage Divider Circuit:**

```text
         Arduino 5V
             |
           10 kΩ
          Resistor
             |
             +-------- Arduino Analog Pin
             |
         Flex Sensor
             |
         Arduino GND
```

When a finger bends, the flex sensor resistance increases, resulting in an increased analog voltage at the corresponding Arduino input.

**Sensor Pin Configuration**

| Sensor | Finger Channel | Arduino Pin |
|---|---|---|
| S1 | Finger 1 | A0 |
| S2 | Finger 2 | A1 |
| S3 | Finger 3 | A2 |
| S4 | Finger 4 | A3 |

**Calibrated Sensor Thresholds**

| Sensor | Bend Threshold | Release Threshold |
|---|---:|---:|
| S1 | 330 | 305 |
| S2 | 265 | 245 |
| S3 | 260 | 235 |
| S4 | 290 | 272 |

These are the calibrated ADC thresholds used in the current prototype.

### B. DFPlayer Mini Connections

| DFPlayer Mini | Arduino Uno | Description |
|---|---|---|
| VCC | 5V | Power supply |
| GND | GND | Common ground |
| TX | D10 | SoftwareSerial RX |
| RX | D11 through 1 kΩ resistor | SoftwareSerial TX |
| SPK1 | Speaker terminal 1 | Audio output |
| SPK2 | Speaker terminal 2 | Audio output |

**Note:** Connect the speaker directly between SPK1 and SPK2. Do not connect either speaker terminal to GND.

## 6. Working Principle

The system operates through the following stages:

1. **Finger Movement Detection:** Four flex sensors mounted on the glove detect individual finger bending.
2. **Voltage Conversion:** The resistance changes are converted into analog voltage signals using 10 kΩ voltage divider circuits.
3. **Analog Reading:** Arduino Uno reads the four sensor channels through A0–A3.
4. **Signal Filtering:** Sensor values are monitored at 50 ms intervals, ignoring invalid readings such as 0 and values greater than or equal to 900.
5. **Gesture Stabilization:** Individual bend and release thresholds with hysteresis prevent unwanted switching. A 250 ms settling window allows combined finger movements to stabilize.
6. **Binary Gesture Decoding:** The four finger states are converted into a 4-bit binary pattern.
7. **Text and Voice Conversion:** The recognized gesture is mapped to its corresponding message and MP3 track.
8. **Audio Playback:** DFPlayer Mini plays the selected voice message through the connected speaker at volume level 28.
9. **Reset Condition:** The system waits until all four fingers return to their straight positions before accepting another gesture.

## 7. Gesture Recognition and Audio Mapping

The system recognizes eight predefined gestures using four sensor inputs.

| MP3 File | Voice Message | S1 | S2 | S3 | S4 | Binary Pattern |
|---|---|---|---|---|---|---|
| 0001.mp3 | HI | Bent | Bent | Bent | Bent | `1111` |
| 0002.mp3 | THANK YOU | Bent | Straight | Straight | Straight | `0001` |
| 0003.mp3 | GOOD MORNING | Straight | Bent | Straight | Straight | `0010` |
| 0004.mp3 | YES | Straight | Straight | Bent | Straight | `0100` |
| 0005.mp3 | NO | Straight | Straight | Straight | Bent | `1000` |
| 0006.mp3 | PLEASE HELP ME | Bent | Bent | Straight | Straight | `0011` |
| 0007.mp3 | GOOD EVENING | Straight | Straight | Bent | Bent | `1100` |
| 0008.mp3 | GOOD NIGHT | Bent | Bent | Bent | Straight | `0111` |

The binary representation uses S1 as the least significant bit and S4 as the most significant bit.

## 8. Software Requirements

| Software / Library | Purpose |
|---|---|
| Arduino IDE | Firmware development and uploading |
| Arduino C++ | Embedded programming |
| SoftwareSerial | Serial communication with DFPlayer |
| DFRobotDFPlayerMini | MP3 playback control |
| Arduino Serial Monitor | Sensor monitoring and text output |

**Serial Communication:** 9600 baud.

**DFPlayer Volume:** 28.

## 9. MicroSD Card Configuration

The DFPlayer Mini uses a FAT32-formatted 512 MB MicroSD card.

Create a folder named `MP3` in the root directory and store the audio files using four-digit filenames.

```text
MicroSD Card/
│
└── MP3/
    ├── 0001.mp3
    ├── 0002.mp3
    ├── 0003.mp3
    ├── 0004.mp3
    ├── 0005.mp3
    ├── 0006.mp3
    ├── 0007.mp3
    └── 0008.mp3
```

The Arduino firmware selects the corresponding MP3 track based on the recognized gesture.

## 10. Project Development Stages

- [x] Arduino Uno hardware setup
- [x] Four flex sensor voltage divider connections
- [x] Individual sensor testing
- [x] Analog sensor value monitoring
- [x] Sensor bend and release threshold calibration
- [x] DFPlayer Mini integration
- [x] Speaker audio output testing
- [x] Gesture decoding implementation
- [x] Multi-finger gesture settling logic
- [x] Eight predefined audio track mappings
- [x] Text output through Serial Monitor
- [ ] Complete wearable glove integration and final validation

## 11. Applications

- Assistive communication prototypes
- Sign language learning and demonstration systems
- Patient communication assistance
- Wearable electronics
- Human-machine interaction
- Embedded systems educational projects

## 12. Future Enhancements

- Integrate a 0.96-inch SSD1306 OLED display to show recognized messages.
- Add a fifth flex sensor to increase gesture recognition possibilities.
- Migrate to ESP32 for additional GPIO and peripheral support.
- Integrate an MPU6050 accelerometer and gyroscope for wrist movement recognition.
- Design a compact custom PCB.
- Add a rechargeable battery system for portable operation.
- Expand the predefined gesture vocabulary.

## 13. Limitations

- The current prototype recognizes only eight predefined static finger combinations.
- It does not translate complete natural sign language sentences.
- Sensor thresholds require calibration depending on individual flex sensor characteristics.
- Similar finger combinations may produce overlapping sensor readings.
- Voice output is limited to prerecorded MP3 messages.

## 14. Repository Structure

```text
Sign-Language-to-Text-and-Voice/
│
├── AUDIO_FILES/
│   └── MP3 audio resources
│
├── Code/
│   └── Arduino firmware (.ino)
│
├── Visuals/
│   └── Project photographs and demonstrations
│
├── Circuit.png
│
└── README.md
```

## 15. Conclusion

This project demonstrates the practical integration of resistive flex sensors, Arduino Uno, and DFPlayer Mini to develop a low-cost wearable assistive communication prototype.

By combining calibrated sensor thresholds, hysteresis, a settling mechanism, and 4-bit gesture decoding, the system converts eight predefined hand gestures into corresponding text and prerecorded voice messages.

The project provides practical experience in embedded C++ programming, analog sensor interfacing, voltage divider circuits, serial communication, and hardware integration.

---

**Project Domain:** Embedded Systems | Assistive Technology | Sensor Interfacing

**Microcontroller:** Arduino Uno (ATmega328P)

**Input:** 4 Flex Sensors

**Output:** Serial Text + DFPlayer Mini + Speaker

**Gesture Recognition:** 4-bit Binary Logic

**Connectivity:** Standalone Embedded System (No Wi-Fi / Bluetooth)
