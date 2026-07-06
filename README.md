# Smart Insole for Women's Safety

An innovative, hands-free wearable electronic solution designed to discreetly broadcast real-time distress telemetry during personal safety emergencies. Developed and showcased as a functional prototype at **Hackezee'24, PES University**.

---

## Executive Summary
Recent global and regional metrics emphasize an urgent demand for innovative, low-profile personal safety systems. Traditional smartphone-based alert applications often fail when a victim cannot safely reach or unlock their phone. 

This project addresses that gap by moving the activation trigger to a wearable smart insole embedded with force-sensing infrastructure. By utilizing localized foot-tapping sequences that bypass the need for hands or voice, a user can instantly broadcast their precise GPS spatial coordinates over a cellular network completely unnoticed.

---

## Hardware System Architecture

The hardware layout balances microcomputing efficiency, physical reliability, and embedded power limits.

### Component Matrix
* **Microcontroller Core:** Arduino Uno
* **Force Interface:** Force Sensitive Resistor (FSR) placed strategically beneath the heel matrix
* **Cellular Communications:** SIM800C GSM Module
* **Spatial Tracking:** NEO-6M GPS Sensor
* **Indicators & Safeties:** High-brightness Blue & Green LEDs, Hardware Kill Switch, Dedicated Emergency Button
* **Circuit Passives:** 6.8k Ω pull-down configuration resistor

For explicit peripheral pin maps, please consult the complete [Hardware Specifications Folder](./hardware/specifications.md).

---

## Core Operational Logic & State Flow

The device maps analog force inputs into real-time string arrays to detect intent while preventing false alerts.

1. **Continuous Force Sampling:** The MCU constantly reads voltage changes via the heel's FSR. Unloaded states hold high resistance; physical impacts drop resistance to trigger an analog voltage spike.
2. **Dynamic Windowing:** Inputs exceeding a calibrated baseline threshold (600) generate a logical `1` flag, while ambient baselines record a logical `0`. These are shifted through a fixed historical array.
3. **Deterministic Pattern Recognition:** The embedded software compares incoming frames against two hardcoded validation vectors:
   * `1100110011` (Pattern 1)
   * `11011011`     (Pattern 2)
4. **False Alarm Mitigation Window:** If a pattern matches, a blue status LED ignites, initiating a strict **6-second fallback countdown**. The user can hit a hidden physical kill switch during this window to instantly abort transmission if the activation was accidental.
5. **Payload Transmission:** Once the 6-second window clears safely, the MCU interfaces with the NEO-6M GPS sensor via UART to parse raw NMEA sentences. It passes this spatial payload to the SIM800C transceiver, which fires off a high-priority distress SMS to pre-configured contact endpoints.
6. **Visual Telemetry Feedback:** A green success LED lights up for 3000ms upon successful AT command execution sequences before restarting the main loops.

---

## Prototype Visuals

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

## Performance, Peer, and Jury Reviews

### Hackezee'24 Review Summary
* **Academic & Peer Reception:** Highly praised by senior undergraduate researchers (5th and 7th semesters) from the ECE Department for its hands-free functionality and rapid signal conversion.
* **Jury Engineering Assessment:** The review panel noted that standard GSM architectures face vulnerabilities in shielded or remote tracking zones where network signals drop. Moving away from traditional GSM networks was recommended to improve safety resilience.

---

## Future Research Trajectories

To transform this proof-of-concept into a market-ready application for graduate-level work, the following areas are prioritized:
1. **TinyML Gait Modeling:** Integrating low-power Edge AI frameworks to learn an individual's unique walking characteristics. This helps filter out normal running or stomping to isolate emergency taps dynamically.
2. **Alternative Long-Range Mesh Telemetry:** Transitioning from terrestrial GSM modules to satellite-linked transceivers or hybrid sub-GHz LoRaWAN configurations to address remote black-box dead zones.
3. **Kinetic Power Generation:** Embedding piezoelectric elements or triboelectric nanogenerators directly into the structural footbeds to trick-charge local lithium-polymer cells via energy harvesting during standard motion.
4. **Adaptive Sensor Auto-Calibration:** Re-writing the core logic to automatically adjust the target threshold matrix based on the user's weight when worn, optimizing cross-user performance.
