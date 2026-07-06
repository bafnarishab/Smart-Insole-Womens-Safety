# Smart Insole for Women's Safety

[cite_start]An innovative, hands-free wearable electronic solution designed to discreetly broadcast real-time distress telemetry during personal safety emergencies[cite: 3]. [cite_start]Developed and showcased as a functional prototype at **Hackezee'24, PES University**[cite: 303].

---

## 📌 Executive Summary
[cite_start]Recent global and regional metrics emphasize an urgent demand for innovative, low-profile personal safety systems[cite: 11]. [cite_start]Traditional smartphone-based alert applications often fail when a victim cannot safely reach or unlock their phone[cite: 6]. 

[cite_start]This project addresses that gap by moving the activation trigger to a wearable smart insole embedded with force-sensing infrastructure[cite: 4]. [cite_start]By utilizing localized foot-tapping sequences that bypass the need for hands or voice, a user can instantly broadcast their precise GPS spatial coordinates over a cellular network completely unnoticed[cite: 5, 6].

---

## 🛠️ Hardware System Architecture

[cite_start]The hardware layout balances microcomputing efficiency, physical reliability, and embedded power limits[cite: 12].

### Component Matrix
* [cite_start]**Microcontroller Core:** Arduino Uno [cite: 12]
* [cite_start]**Force Interface:** Force Sensitive Resistor (FSR) placed strategically beneath the heel matrix [cite: 12, 22]
* [cite_start]**Cellular Communications:** SIM800C GSM Module [cite: 12]
* [cite_start]**Spatial Tracking:** NEO-6M GPS Sensor [cite: 12]
* [cite_start]**Indicators & Safeties:** High-brightness Blue & Green LEDs, Hardware Kill Switch, Dedicated Emergency Button [cite: 12, 85, 86]
* [cite_start]**Circuit Passives:** 6.8k $\Omega$ pull-down configuration resistor [cite: 12]

For explicit peripheral pin maps, please consult the complete [Hardware Specifications Folder](./hardware/specifications.md).

---

## ⚙️ Core Operational Logic & State Flow

[cite_start]The device maps analog force inputs into real-time string arrays to detect intent while preventing false alerts[cite: 24, 36].

1. [cite_start]**Continuous Force Sampling:** The MCU constantly reads voltage changes via the heel's FSR[cite: 22]. [cite_start]Unloaded states hold high resistance; physical impacts drop resistance to trigger an analog voltage spike[cite: 14, 15].
2. [cite_start]**Dynamic Windowing:** Inputs exceeding a calibrated baseline threshold ($600$) generate a logical `1` flag, while ambient baselines record a logical `0`[cite: 24, 118]. [cite_start]These are shifted through a fixed historical array[cite: 154, 156].
3. [cite_start]**Deterministic Pattern Recognition:** The embedded software compares incoming frames against two hardcoded validation vectors[cite: 31]:
   * [cite_start]`1100110011` (Pattern 1) [cite: 31, 111]
   * [cite_start]`11011011`     (Pattern 2) [cite: 31, 111]
4. [cite_start]**False Alarm Mitigation Window:** If a pattern matches, a blue status LED ignites, initiating a strict **6-second fallback countdown**[cite: 27, 34, 36]. [cite_start]The user can hit a hidden physical kill switch during this window to instantly abort transmission if the activation was accidental[cite: 36, 37].
5. [cite_start]**Payload Transmission:** Once the 6-second window clears safely, the MCU interfaces with the NEO-6M GPS sensor via UART to parse raw NMEA sentences[cite: 5, 40]. [cite_start]It passes this spatial payload to the SIM800C transceiver, which fires off a high-priority distress SMS to pre-configured contact endpoints[cite: 5, 236].
6. [cite_start]**Visual Telemetry Feedback:** A green success LED lights up for 3000ms upon successful AT command execution sequences before restarting the main loops[cite: 42, 45, 240].

---

## 🖼️ Prototype Visuals

### 1. Structural Sole Frame
The chassis features custom side supports designed to hold weight while shielding the interior component wiring from physical stress.

![Structural Chassis](./media/insole_chassis.jpg)

### 2. Signal Verification Bench
Initial verification testing of the FSR thresholds, data array shifts, and status LED indicators.

![Hardware Test Bench](./media/breadboard_testbench.jpg)

### 3. Integrated Wearable Profile
The fully enclosed system layout shows how the circuit boards fit within the sole profile.

![Integrated System Design](./media/integrated_prototype.jpg)

---

## 📊 Performance, Peer, and Jury Reviews

### Hackezee'24 Review Summary
* [cite_start]**Academic & Peer Reception:** Highly praised by senior undergraduate researchers (5th and 7th semesters) from the ECE Department for its hands-free functionality and rapid signal conversion[cite: 303].
* [cite_start]**Jury Engineering Assessment:** The review panel noted that standard GSM architectures face vulnerabilities in shielded or remote tracking zones where network signals drop[cite: 304]. [cite_start]Moving away from traditional GSM networks was recommended to improve safety resilience[cite: 305].

---

## 🚀 Future Research Trajectories

To transform this proof-of-concept into a market-ready application for graduate-level work, the following areas are prioritized:
1. [cite_start]**TinyML Gait Modeling:** Integrating low-power Edge AI frameworks to learn an individual's unique walking characteristics[cite: 308]. [cite_start]This helps filter out normal running or stomping to isolate emergency taps dynamically[cite: 309].
2. [cite_start]**Alternative Long-Range Mesh Telemetry:** Transitioning from terrestrial GSM modules to satellite-linked transceivers or hybrid sub-GHz LoRaWAN configurations to address remote black-box dead zones[cite: 310].
3. [cite_start]**Kinetic Power Generation:** Embedding piezoelectric elements or triboelectric nanogenerators directly into the structural footbeds to trick-charge local lithium-polymer cells via energy harvesting during standard motion[cite: 311].
4. [cite_start]**Adaptive Sensor Auto-Calibration:** Re-writing the core logic to automatically adjust the target threshold matrix based on the user's weight when worn, optimizing cross-user performance[cite: 312].
