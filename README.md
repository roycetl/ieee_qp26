# UCSD IEEE Quarterly Project '26 — Team #8

This repository houses the firmware and hardware layout for an Arduino-based ultrasonic smart lock system. 

## Project Overview
The system uses an ultrasonic sensor to monitor proximity and drive a servo motor. To prevent accidental triggers, the system implements a strict multi-pass timing window logic that ensures the lock only actuates when a specific hand gesture sequence is performed.

## Hardware Configuration
* **Ultrasonic Sensor (Trig Pin):** Digital Pin 9[cite: 1].
* **Ultrasonic Sensor (Echo Pin):** Digital Pin 10[cite: 1].
* **Servo Motor (Signal Pin):** Digital Pin 8[cite: 1].

## System Logic & How It Works
* **Proximity Boundary:** The sensor scans for targets within a close-range threshold of **5.0 cm**[cite: 1].
* **Multi-Pass Triggering:** The user must execute **3 distinct hand passes** to activate the mechanism[cite: 1].
* **Temporal Window:** All 3 required passes must occur within a fast-moving **3000ms (3-second) window**[cite: 1]. If the time expires before the third pass, the internal counter resets[cite: 1].
* **Debounce Verification:** A **400ms debounce buffer** prevents a single stationary object from falsely inflating the pass count[cite: 1].
* **Servo Actuation:** Once 3 valid passes are verified, the servo motor rotates to **180°** to unlock[cite: 1].
* **Automatic Reset:** The system maintains the unlocked state for **2000ms (2 seconds)**[cite: 1]. After this delay, the servo moves back to **0°** to re-engage the lock[cite: 1].

## Circuit Schematic
![Ultrasonic Servo Circuit](ultrasonic_servo_circuit_spacious.svg)
