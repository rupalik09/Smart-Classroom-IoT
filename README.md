
# 🏫 Smart Classroom – IoT Environment Monitoring System

An ESP32-based Smart Classroom project designed to monitor classroom environmental conditions using IoT sensors and a web-based dashboard.

The system connects to Wi-Fi and hosts a web server, allowing users to access real-time classroom sensor information through a browser using the ESP32's IP address.

## 🚀 Features

- **Temperature Monitoring:** Measures classroom temperature using the DHT11 sensor.
- **Humidity Monitoring:** Monitors classroom humidity.
- **Light Detection:** Detects classroom light conditions using an LDR sensor.
- **Motion Detection:** Detects movement using a PIR sensor.
- **Automatic LED Control:** Turns the LED ON when darkness is detected.
- **Web Dashboard:** Displays sensor information through a browser.
- **Wi-Fi Connectivity:** Uses ESP32 Wi-Fi connectivity to host the dashboard.

## 🛠️ Technologies & Components

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| DHT11 | Temperature and humidity monitoring |
| LDR Sensor | Light detection |
| PIR Sensor | Motion detection |
| LED | Automatic lighting |
| Arduino IDE | Programming |
| Wi-Fi | Wireless connectivity |
| Web Server | Dashboard hosting |

## 🔌 Pin Configuration

| Component | ESP32 GPIO Pin |
|---|---|
| DHT11 | GPIO 25 |
| LED | GPIO 33 |
| LDR Digital Output | GPIO 27 |
| PIR Sensor | GPIO 26 |

## ⚙️ How It Works

1. ESP32 connects to a Wi-Fi network or mobile hotspot.
2. Sensors collect classroom environmental information.
3. ESP32 processes the sensor readings.
4. A web server hosted on ESP32 provides the dashboard.
5. Users access the dashboard using the ESP32 IP address in a web browser.
6. The LED automatically turns ON when darkness is detected.

## 📡 Dashboard Access

1. Upload the Arduino code to ESP32 using Arduino IDE.
2. Connect ESP32 to your Wi-Fi network or mobile hotspot.
3. Check the IP address displayed by ESP32.
4. Open the IP address in a browser connected to the same network.
5. View the Smart Classroom dashboard.

## 🎯 Project Objective

The objective of this project is to develop an IoT-based classroom monitoring system that helps monitor environmental conditions and provides automatic lighting control through ESP32.

## 👩‍💻 Developer

**Rupali Kadam**

GitHub: [@rupalik09](https://github.com/rupalik09)

---

⭐ If you find this project interesting, consider giving it a star!
