# Working Principle

## 1. Signal Acquisition

EEG electrodes capture electrical activity from the brain.
These signals are extremely weak and require amplification.

---

## 2. Signal Amplification

The BioAmp EXG module amplifies the signal and sends it to the ESP32.

---

## 3. Signal Processing

The ESP32 performs real-time processing:

* Noise removal using notch filter
* Signal smoothing
* FFT for frequency analysis

---

## 4. Feature Extraction

The system calculates power in different frequency bands:

* Delta (0.5–4 Hz)
* Theta (4–8 Hz)
* Alpha (8–13 Hz)
* Beta (13–30 Hz)
* Gamma (30–45 Hz)

---

## 5. Decision Logic

* Beta activity is used as control input
* Threshold-based system determines ON/OFF state
* Stability condition ensures reliable switching

---

## 6. Output Control

* Relay module controls appliance (LED)
* LED simulates real-world appliance behavior

---

## 7. Future Extension

This pipeline can be extended to:

* Emergency detection
* Multi-signal classification
* Smart home automation systems
