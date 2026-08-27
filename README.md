# RespireSense: Contactless Ultrasonic Respiratory Rate Monitor

A non-invasive, Arduino-based respiratory monitoring system that measures breathing patterns using an ultrasonic sensor (HC-SR04). This project was developed as part of the Skill Development Course (Level 1: Sensors and System Engineering) at the College of Engineering, Guindy, Anna University.

## 📌 Project Overview
Traditional respiratory monitoring methods like spirometry and capnography are often intrusive, expensive, and confined to clinical settings. Respire Sense offers a contactless, cost-effective alternative by detecting chest wall movements during inhalation and exhalation. 

**Key Features:**
*   **Contactless Monitoring:** Uses sound waves (HC-SR04) to measure chest expansion/contraction from 30–50 cm away.
*   **Real-Time BPM Calculation:** Automatically calculates Breaths Per Minute (BPM) over a 60-second interval.
*   **Emergency Alerts:** Triggers visual/auditory alerts if BPM falls outside the normal adult range (12–20 BPM) or if apnea (no breathing) is detected for >10 seconds.
*   **Power Efficient:** Implements periodic sleep modes for prolonged monitoring.

## 🛠️ Hardware Requirements
*   Arduino Uno
*   Ultrasonic Sensor (HC-SR04)
*   Buzzer / LED (Alert Mechanism)
*   Breadboard & Jumper Wires

## 📸 Circuit & Schematic Diagrams

![Circuit Diagram](Circuit_Diagram.jpg)

![Schematic Diagram](Schematic_Circuit_Diagram.jpg)
## ⚙️ How It Works
1.  **Distance Measurement:** The ultrasonic sensor emits high-frequency sound pulses. The time taken for the echo to return calculates the distance to the chest.
2.  **Cycle Detection:** 
    *   Exhalation (chest moves outward) = Distance decreases (Trough)
    *   Inhalation (chest moves inward) = Distance increases (Peak)
3.  **Signal Processing:** A 1.5 cm threshold filter is applied to eliminate motion artifacts and environmental noise.

## 🚀 Potential Applications
*   **Sleep Apnea Detection:** Identifies breathing pauses during sleep.
*   **Infant Monitoring:** Non-intrusive monitoring to prevent SIDS.
*   **Elderly Care:** Safe, continuous tracking for patients with COPD or asthma.

## 📝 Authors
*   Hareesh Karthikeyan G 
*   Nitiswaar S 
*   Shanmuga Priya J
*(Guided by Dr. M. Sasikala and Dr. S. Poonguzhali, Anna University)*
