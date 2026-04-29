# Hardware Components & Connections

## Components Used

* Gel-based EEG Electrodes
* BioAmp EXG Sensor
* ESP32 Dev Board
* Relay Module
* LED (Prototype Appliance)
* Jumper Wires & Snap Cables

---

## Connection Overview

### EEG Electrodes → BioAmp

* Electrodes placed on scalp
* Connected via snap cables

### BioAmp → ESP32

* Output signal → ESP32 analog input pin
* Power & ground connected

### ESP32 → Relay Module

* GPIO pin controls relay
* Relay switches appliance (LED)

---

## Notes

* Proper grounding is essential for stable signals
* Signal noise increases with poor electrode contact
* BioAmp amplifies very low EEG signals for processing
