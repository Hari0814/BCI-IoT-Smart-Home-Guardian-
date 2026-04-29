# EEG-Based Smart Home Control System using ESP32

> A real-time EEG signal processing system that detects brainwave patterns and controls electrical appliances using embedded decision logic.

---

## 🎥 Demo

[Watch Demo Video](media/demo.mp4)

---

## 🚨 Problem

Elderly individuals or physically challenged users often struggle to interact with traditional input systems. There is a need for intuitive, hands-free control mechanisms.

Additionally, unsafe conditions (e.g., appliances left ON during abnormal health states) can pose serious risks.

---

## 💡 Solution

This project implements a Brain-Computer Interface (BCI) system that:

* Captures EEG signals using electrodes
* Processes signals in real-time using digital signal processing
* Extracts brainwave frequency bands
* Uses neural activity (beta waves) to control appliances
* Provides a foundation for future emergency detection systems
> Developed and tested using Arduino IDE with ESP32

---

## ⚙️ System Architecture

EEG Electrodes → BioAmp → ESP32 → Signal Processing → Decision Logic → Relay → Appliance

---

## 🔌 Hardware Components

* Gel-based EEG Electrodes
* BioAmp EXG Sensor
* ESP32 Dev Board
* Snap Cables
* Jumper Wires
* Relay Module
* LED (Prototype Appliance)

---

## 💻 Tech Stack

* C++ (Arduino Framework)
* ArduinoFFT Library
* Embedded Signal Processing

---

## ⚙️ Technical Approach

### Signal Acquisition
- BioAmp EXG captures EEG signals  
- ESP32 processes signals in real-time  

### Signal Processing
- Filtering (Notch + Bandpass)
- FFT-based frequency analysis  
- Bandpower calculation  

### Decision Logic
- Threshold-based detection  
- Stability condition (3 seconds)  

### Output Actions
- Relay-based appliance control  
- (Future) Alert system integration  

## 🧠 Signal Processing Pipeline

1. **Signal Acquisition**

   * EEG signals captured via electrodes

2. **Noise Removal**

   * Notch filter (removes electrical noise)
   * Bandpass filter (EEG range isolation)

3. **Sampling**

   * 512 Hz sampling rate
   * 256 sample buffer

4. **FFT Analysis**

   * Frequency domain transformation

5. **Bandpower Extraction**

   * Delta (0.5–4 Hz)
   * Theta (4–8 Hz)
   * Alpha (8–13 Hz)
   * Beta (13–30 Hz)
   * Gamma (30–45 Hz)

6. **Feature Calculation**

   * Relative power (%) of each band

7. **Smoothing**

   * Exponential smoothing to reduce noise

---

## ⚡ Control Logic

* Beta wave activity is used as the control signal

* If beta power exceeds threshold:
  → Appliance turns OFF

* If below threshold:
  → Appliance turns ON

* Stability condition:

  * Signal must remain consistent for **3 seconds** before triggering

> Decision is based on relative beta band power compared to total signal power.

---

## 🔄 System Flow

Signal Acquisition  
→ Pre-processing & Filtering  
→ Abnormality Detection  
→ Decision Logic  
→ Emergency Action  
→ Caregiver Notification

## 🧠 Signal Processing Flow

Raw Signal  
→ Notch Filter (Noise Removal)  
→ Bandpass Filter  
→ Sampling (512 Hz)  
→ FFT (256 samples)  
→ Frequency Bands Extraction  
→ Relative Power Calculation  
→ Smoothing  
→ Decision Logic  

## ❓ Why FFT?

EEG signals are time-domain signals.  
FFT converts them into frequency domain, allowing extraction of meaningful brainwave patterns like alpha, beta, and gamma waves.

## ▶️ How to Run the Project

### 🔧 Prerequisites

* Arduino IDE installed
* ESP32 board support installed in Arduino IDE
* Required library:

  * `arduinoFFT`

---

### ⚙️ Setup Instructions

1. Clone the repository:

```bash
git clone https://github.com/krishtech11/EEG-Smart-Home-BCI.git
```

2. Open the project in Arduino IDE:

   * Open `src/main.cpp` in Arduino IDE and upload it to the ESP32 board.

3. Select the correct board:

   * Go to **Tools → Board → ESP32 Dev Module**

4. Select the correct port:

   * **Tools → Port → (Your ESP32 Port)**

---

### 🔌 Hardware Setup

* Connect EEG electrodes to BioAmp
* Connect BioAmp output to ESP32 analog input pin
* Connect relay module to GPIO pin
* Connect LED (as appliance prototype)

---

### ▶️ Upload & Run

1. Upload the code to ESP32
2. Open Serial Monitor (Baud Rate: 115200)
3. Observe brainwave values and system logs

---

### 💡 Usage

* System monitors beta wave activity
* If beta activity exceeds threshold:

  * Relay turns OFF (appliance OFF)
* If below threshold:

  * Relay turns ON (appliance ON)

---

### ⚠️ Notes

* Ensure proper electrode placement for stable signals
* Avoid electrical noise interference
* Initial readings may fluctuate — allow stabilization time


## 📊 Results

* Real-time EEG signal acquisition achieved
* Stable appliance control using brain signals
* Noise-resistant switching using smoothing + hold logic

---

## 📊 EEG Signal Visualization

### 🟢 Normal State
![Normal](media/images/Normal_State.png)

### 🔴 Trigger Event
![Trigger](media/images/Trigger_State.png)

### ⚡ System Response
![Output](media/images/Response_Logic.png)

### 🧠 Band Mapping

- value1 → Delta  
- value2 → Theta  
- value3 → Alpha  
- value4 → Beta  
- value5 → Gamma  

## 📊 Output Example

The system outputs real-time band power values via Serial Monitor and triggers relay actions based on beta wave activity.

> When beta activity remains above threshold for 3 seconds,  
> the system turns OFF the relay (appliance).

> ⚠️ Note: Current implementation is a prototype using EEG beta-wave control.  
> Emergency detection and IoT alert features are part of future scope.

---

## ⚠️ Limitations

* Uses only beta band for control
* Fixed threshold (no user calibration)
* No ML-based classification
* Prototype tested on LED only

---

## 🌍 Impact

- Improves elderly safety and independent living  
- Prevents accidents caused by unattended appliances  
- Reduces caregiver stress through continuous monitoring  
- Enables faster emergency response  

## 💰 Cost Breakdown

| Component            | Price (INR) |
|---------------------|------------|
| BioAmp EXG Pill     | ₹2599      |
| ESP32               | ₹950       |
| Electrodes          | ₹500       |
| Cables              | ₹500       |
| Jumper Wires        | ₹150       |

**Total Cost ≈ ₹4700**

## ⚠️ Challenges

- Signal noise and interference  
- False positives/negatives  
- Hardware reliability  
- User adoption  

### Solutions

- Filtering and smoothing  
- Multi-sensor integration (future)  
- Better hardware design  

## 🚀 Future Scope

* Multi-band anomaly detection (alpha, gamma, etc.)
* Machine learning for brain signal classification
* Emergency detection system integration
* Mobile alert system (IoT-based)
* Full smart home integration

---

## 📁 Project Structure

```
BCI-System/
├── src/
├── hardware/
├── media/
├── docs/
└── README.md
```

---

## 👨‍💻 Author

Hari Kumar
