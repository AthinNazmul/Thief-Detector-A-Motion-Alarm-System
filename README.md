<h1 align="center">🚨 Thief Detector | ESP32 based Motion Alarm System</h1>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-blue?style=flat-square" />
  <img src="https://img.shields.io/badge/Sensor-MPU9250-green?style=flat-square" />
  <img src="https://img.shields.io/badge/Interface-Bluetooth-orange?style=flat-square" />
  <img src="https://img.shields.io/badge/License-MIT-lightgrey?style=flat-square" />
</p>

<p align="center">
  <img src="https://raw.githubusercontent.com/AthinNazmul/Thief-Detector-ESP32/main/banner.png" width="80%" alt="Thief Detector Banner">
</p>

---

### 🧠 Overview

**Thief Detector** is a smart motion-based alarm system built on **ESP32** using an **MPU9250 accelerometer/gyroscope**.  
It detects movement, triggers an alarm, and can be armed/disarmed over **Bluetooth** using simple commands.

---

### ⚙️ Features

- 📱 **Bluetooth control** (`w` = arm, `s` = disarm)  
- 🔄 **Automatic calibration** for stable motion sensing  
- 🚨 **Buzzer + LED** alerts for real-time status  
- ⏱️ **Auto-reset** after inactivity  
- 💡 **Smooth filtering** and **hysteresis** for accurate detection  
- 🔋 Low power, compact design suitable for portable security setups  

---

### 🧩 Components Used

| Component | Description |
|------------|-------------|
| **ESP32** | Microcontroller with built-in Bluetooth |
| **MPU9250** | 9-axis motion sensor |
| **Buzzer** | Audible alarm indicator |
| **LED** | Visual alert |
| **Wires + Breadboard** | For connections |
| **Power Source** | 5V USB or battery |

---

### 🔌 Circuit Diagram


```plaintext
        +---------------------+
        |      ESP32          |
        |---------------------|
        | 21 (SDA) -----> MPU9250 SDA
        | 22 (SCL) -----> MPU9250 SCL
        | 23 ---------> Buzzer +
        | 27 ---------> LED +
        | GND ---------> Common Ground
        | 3.3V -------> Sensor VCC
        +---------------------+
```



### 💻 How It Works

1. **Disarmed (Default)**  
   System idle — no detection running.  

2. **Calibration Mode (`w`)**  
   - Collects acceleration data for 3 seconds.  
   - LED blinks during calibration.  

3. **Armed Mode**  
   - Constantly monitors for movement.  
   - If deviation exceeds a threshold → triggers alarm.  

4. **Triggered Mode**  
   - Buzzer + LED blink rapidly.  
   - Automatically resets when movement stops.  

5. **Disarmed Mode (`s`)**  
   - Turns off alarm and stops monitoring.  

---

### 🛠️ Setup Instructions

1. **Clone the repository**
   ```bash
   git clone https://github.com/<your-username>/Thief-Detector-ESP32.git
   cd Thief-Detector-ESP32
   ```

2. **Open in Arduino IDE**
   - Select **ESP32 Dev Module** as board.
   - Connect your ESP32 via USB.

3. **Install Libraries**
   - [`MPU9250_asukiaaa`](https://github.com/asukiaaa/MPU9250_asukiaaa)
   - `BluetoothSerial` (built-in with ESP32)
   - `Wire`

4. **Upload the code** to your board.

5. **Control via Bluetooth**
   - Pair device: **ESP32_Detector**
   - Use any Bluetooth terminal app:
     ```
     w → start calibration & arm
     s → disarm system
     ```

---

### ⚡ Parameters

| Parameter | Purpose | Default |
|------------|----------|----------|
| `alpha` | Smoothing factor for sensor readings | 0.08 |
| `triggerThreshold` | Sensitivity level for motion detection | 0.6 |
| `hysteresis` | Prevents false retriggers | 0.15 |
| `calibTime` | Calibration duration | 3000 ms |
| `triggerConfirmTime` | Motion confirmation time | 1200 ms |
| `movementStopDelay` | Delay before auto-reset | 4000 ms |

---


---

### 🚀 Future Enhancements

- 🔋 Battery monitoring  
- 🌐 WiFi + Blynk app integration  
- 🔔 SMS/Push notifications  
- 📲 Android app for one-tap control  

---

### 👨‍💻 Author

**Nazmul Hasan Athin**  
📍 Bangladesh  
💬 IoT Developer | Robotics Enthusiast | Embedded Systems  
🌐 [GitHub](https://github.com/AthinNazmul)  

---

### 📄 License

Released under the **MIT License**.  
Use, modify, and share freely with proper credit.

---

> _“Technology is best when it brings security and simplicity.”_  
> — Nazmul Hasan Athin
