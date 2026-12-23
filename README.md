# 🍳 Safety Kitchen

![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![Language](https://img.shields.io/badge/Language-C%2B%2B-orange)
![IDE](https://img.shields.io/badge/IDE-Arduino-00979D)
![IoT](https://img.shields.io/badge/IoT-Blynk-green)

An IoT-based smart kitchen safety system designed to improve home safety by detecting gas leaks, fire, and abnormal temperature in real time using ESP32.

---

## 📌 Project Overview

Safety Kitchen is an IoT-based smart safety system that continuously monitors the kitchen environment using multiple sensors. The system detects potential hazards such as gas leaks, fire, and high temperature, then instantly alerts the user through multiple notification channels to help reduce risks and improve home safety.

### 📷 Project Prototype

![](images/prototype.jpg)

---

## ✨ Features

- 🔥 Flame detection
- 💨 Gas leak detection (MQ-2)
- 🌡️ Temperature monitoring
- 💧 Humidity monitoring
- 📟 LCD real-time status display
- 🚨 Buzzer alarm
- 💡 LED status indicator
- 📱 Real-time monitoring using Blynk IoT
- 🌐 Web Dashboard
- 🔔 Mobile push notifications
- 📧 Email alerts

---

## 🛠 Hardware Components

- ESP32
- MQ-2 Gas Sensor
- Flame Sensor
- DHT11 Temperature & Humidity Sensor
- I2C LCD 16x2
- Active Buzzer
- LED
- Resistor
- Breadboard
- Jumper Wires

### 📷 Hardware Setup

![](images/hardware.jpg)

---

## 💻 Software & Technologies

- Arduino IDE
- C++
- ESP32
- Blynk IoT Platform
- Web Dashboard
- Email Notification Service

---

## 📱 Mobile Application

The system is connected to the Blynk IoT mobile application, allowing users to monitor sensor readings in real time and receive instant alerts whenever dangerous conditions are detected.

![](images/blynk-app.jpg)

---

## 🌐 Web Dashboard

The Blynk web dashboard provides a live overview of the kitchen status, displaying sensor readings and the overall system condition from any web browser.

![](images/dashboard.jpg)

---

## 🔔 Mobile Notifications

Whenever a dangerous event occurs, the user immediately receives a push notification on the mobile phone through the Blynk application.

![](images/mobile-notification.jpg)

---

## 📧 Email Alerts

The system automatically sends an email notification when dangerous conditions such as gas leakage or fire are detected.

![](images/email-alert.jpg)

---
## 🎥 Demo Video

Watch the project demonstration on YouTube:

▶️ **[Safety Kitchen Demo](https://youtu.be/0x_wtLYVE0k)**

This video demonstrates the complete system, including gas leak detection, flame detection, temperature monitoring, real-time monitoring through the Blynk mobile application and web dashboard, mobile notifications, and email alerts.

## ⚙️ How It Works

1. Sensors continuously monitor the kitchen environment.
2. ESP32 processes all sensor readings.
3. When dangerous values are detected:
   - LCD displays a warning message.
   - LED turns on.
   - Buzzer sounds.
   - Blynk mobile application updates instantly.
   - Web dashboard displays live sensor values.
   - Mobile push notification is sent.
   - Email alert is sent to the user.

---

## 🌍 Sustainable Development Goals

This project supports:

- **SDG 3 – Good Health and Well-being**
- **SDG 11 – Sustainable Cities and Communities**

---

## 🖼️ Project Poster

![](images/poster.png)

---

## 🚀 Future Enhancements

- SMS notifications
- WhatsApp alerts
- AI-based danger prediction
- Multiple emergency contacts
- Data history and analytics
- Dedicated mobile application

---

## 👩‍💻 Credits

**Repository maintained by Sama Hossam.**

This project was originally developed as the final project for the **Electronics** course at **Nile Valley University** and was later presented at the **Robotics & AI Hackathon**.
