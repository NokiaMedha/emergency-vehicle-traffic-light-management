# 🚦 Smart Emergency Vehicle Management System

## 📌 Overview

The **Smart Emergency Vehicle Management System** is an IoT-based solution designed to improve the movement of emergency vehicles such as ambulances, fire trucks, and police cars in congested urban traffic.

The system dynamically controls traffic signals to create a **clear path (green corridor)** for emergency vehicles, significantly reducing response time and improving public safety.

---

## ❗ Problem Statement

Emergency vehicles often face delays due to:

* Heavy traffic congestion
* Drivers failing to yield
* Static traffic signal systems
* Lack of dedicated emergency lanes

These delays can lead to:

* Loss of lives
* Increased accident severity
* Property damage
* Delayed emergency response

---

## 💡 Proposed Solution

This project introduces a **Smart Traffic Control System** that:

* Detects emergency vehicles within range (~300m–500m)
* Automatically turns signals **green** along the vehicle’s path
* Turns all other directions **red**
* Activates **blinking yellow lights and buzzer alerts** to warn drivers
* Creates a **sequential green corridor** across multiple junctions

---

## 🚀 Key Features

* 📡 LoRa & Zigbee-based communication
* ⚡ Real-time traffic signal prioritization
* 🚨 Preemptive alert system (buzzer + blinking signals)
* 🟢 Continuous green corridor for emergency vehicles
* 🔋 Energy-efficient and scalable system

---

## 🛠️ Technologies Used

* ESP32 Microcontroller
* Arduino (Embedded C)
* LoRa Transmitter
* Zigbee Module
* RFID
* Traffic Light Control System
* Web Dashboard

---

## ⚙️ How It Works

1. Emergency vehicle sends a signal using LoRa/Zigbee
2. System detects the vehicle within a specific range
3. Traffic signals ahead are automatically turned green
4. Other lanes are stopped (red signal)
5. Alerts (buzzer + blinking yellow) warn nearby drivers
6. System repeats across multiple junctions for smooth movement

---

## 🖥️ Web Dashboard Preview

![Dashboard](images/dashboard.png)

---

## 🔄 System Flowchart

![Flowchart](flowchart/flowchart.png)

---

## ▶️ How to Run

### Arduino Setup

1. Open the Arduino code from your Arduino folder
2. Upload to ESP32 using Arduino IDE
3. Connect modules (LoRa, Zigbee, RFID, LEDs)

### Web Dashboard

1. Open dashboard folder
2. Run `index.html` in a browser

---

## 🌍 Impact & Benefits

### 🚑 Social

* Saves lives through faster emergency response
* Improves public safety and awareness

### 💰 Economic

* Reduces healthcare and property damage costs
* Improves efficiency

### 🌱 Environmental

* Reduces fuel consumption
* Lowers emissions and air pollution

---

## 📈 Future Enhancements

* GPS integration
* AI-based traffic prediction
* Mobile app support
* Smart city integration

---

## 📄 License

This project is for educational purposes.
