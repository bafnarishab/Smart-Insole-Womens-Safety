# Hardware Architecture & Configurations

## 1. Bill of Materials (BOM)
* **Microcontroller:** Arduino Uno Board
* **Force Input:** Force Sensitive Resistor (FSR)
* **GSM Module:** SIM800C
* **GPS Module:** NEO-6M Sensor
* **Passive Elements:** 6.8k Ω Resistor
* **Prototyping Framework:** Breadboard, tactile buttons, connecting jumpers, status indicator LEDs

## 2. Microcontroller Pin Topology
| Hardware Peripheral Component | Microcontroller Pin Identity | Operational Configuration |
| :--- | :--- | :--- |
| Force Sensitive Resistor (FSR) | `A0` | Analog Input |
| Safety Kill Switch | `Digital 4` | Input with Internal Pull-up |
| Direct Emergency Bypass Switch | `Digital 2` | Input with Internal Pull-up |
| Primary Blue Status LED Array | `Digital 8` | Digital Output |
| Success Confirmation Green LED | `Digital 9` | Digital Output |
| GSM Software Interface Serial RX | `Digital 10` | Serial Receive Bus |
| GSM Software Interface Serial TX | `Digital 11` | Serial Transmit Bus |
