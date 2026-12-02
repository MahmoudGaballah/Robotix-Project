<div align="center">

<img src="assets/banner.svg" alt="Smart Infant Incubator" width="100%"/>

<a href="https://git.io/typing-svg">
  <img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=600&size=20&pause=1000&color=22D3EE&center=true&vCenter=true&width=700&lines=Monitoring+Temperature+in+real+time...;Filtering+air+with+smart+dust+sensing...;Analyzing+Oxygen+levels+24%2F7...;Guarding+the+lid+with+ultrasonic+radar...;Built+by+ROBOTIX+%E2%9D%A4+for+tiny+heroes" alt="Typing SVG" />
</a>

<br/>

![Arduino](https://img.shields.io/badge/Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/Embedded_C++-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Sensors](https://img.shields.io/badge/Sensors-4-22d3ee?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Prototype-f59e0b?style=for-the-badge)
![License](https://img.shields.io/badge/License-MIT-34d399?style=for-the-badge)
![Team](https://img.shields.io/badge/Team-ROBOTIX-a78bfa?style=for-the-badge)

<br/>

[**Features**](#-features) &nbsp;•&nbsp; [**Architecture**](#-system-architecture) &nbsp;•&nbsp; [**Hardware**](#-hardware) &nbsp;•&nbsp; [**Pin Map**](#-pin-map) &nbsp;•&nbsp; [**Quick Start**](#-quick-start) &nbsp;•&nbsp; [**Roadmap**](#-roadmap) &nbsp;•&nbsp; [**Team**](#-team)

</div>

<img src="assets/divider.svg" width="100%"/>

> [!WARNING]
> **Academic prototype only.** This is **not** a certified medical device and must never be used on a real patient.

## 🛰️ SYSTEM.BOOT

<div align="center">
<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&size=15&duration=2500&pause=600&color=34D399&center=true&vCenter=true&width=520&height=130&lines=[+OK+]+Temperature+loop+.......+ONLINE;[+OK+]+Humidity+monitor+.......+ONLINE;[+OK+]+Air-quality+(dust)+.....+ONLINE;[+OK+]+Oxygen+analyzer+.......+CALIBRATED;[+OK+]+Lid+ultrasonic+guard+...+ARMED;>>>+INCUBATOR+STATUS:+NOMINAL" alt="boot log"/>
</div>

<img src="assets/divider.svg" width="100%"/>

## 📖 Overview

Premature infants cannot regulate their own body temperature or tolerate poor air quality. This project is a **sensor-driven, closed-loop incubator** that measures its internal environment every second, drives heating and ventilation automatically, and raises **instant alarms** when any parameter leaves its safe envelope.

<div align="center">

| ⏱️ Sampling | 🌡️ Target Temp | 🧠 Control | 🫁 O₂ Window | 🌫️ Dust Limit | 🚪 Lid Alarm |
|:-:|:-:|:-:|:-:|:-:|:-:|
| **1 Hz** | **36.5 ± 0.3 °C** | **Hysteresis + cutoff** | **19.5 – 25 %** | **75 µg/m³** | **10 s** |

</div>

<img src="assets/divider.svg" width="100%"/>

## ✨ Features

<table>
<tr>
<td width="50%">

### 🌡️ Thermal Regulation
Heater relay switched with hysteresis to prevent relay chatter, plus a **hard cutoff** above 37.8 °C.

### 💧 Humidity Telemetry
Read from the same DHT22 for a full climate picture.

### 🌫️ Air-Quality Control
Optical dust sensor automatically starts the ventilation fan.

### 🫁 Oxygen Safety
Auto-calibrated against ambient air (20.9 %), alarming on **hypoxia and hyperoxia**.

</td>
<td width="50%">

### 📡 Lid Intrusion Detection
Ultrasonic ranging detects an open canopy and alarms after 10 s.

### 🖥️ Dual-Page LCD HMI
Live readings rotate every 3 seconds.

### 🚨 Audible + Visual Alarms
Buzzer with red/green status LEDs.

### 📈 Machine-Readable Logs
CSV over UART, ready for Serial Plotter, Excel or Python.

</td>
</tr>
</table>

<img src="assets/divider.svg" width="100%"/>

## 🧠 System Architecture

<div align="center">
  <img src="assets/dataflow.svg" alt="Animated data flow" width="100%"/>
</div>

### Control State Machine

```mermaid
stateDiagram-v2
    [*] --> CALIBRATE
    CALIBRATE --> MONITOR: O2 baseline stored
    MONITOR --> HEATING: T < 36.2 C
    HEATING --> MONITOR: T > 36.8 C
    MONITOR --> VENTILATING: Dust > 75 ug/m3
    VENTILATING --> MONITOR: Dust normal
    MONITOR --> ALARM: Out-of-range reading
    HEATING --> ALARM: T > 37.8 C (cutoff)
    ALARM --> MONITOR: Condition cleared
```

<img src="assets/divider.svg" width="100%"/>

## 🔧 Hardware

| # | Component | Role | Interface |
|:-:|---|---|---|
| 1 | Arduino Uno / Nano | Main MCU | — |
| 2 | DHT22 | Temperature + humidity | Digital (1-wire) |
| 3 | GP2Y1010AU0F | Particulate / dust | Analog + LED pulse |
| 4 | ME2-O2 *(or DFRobot Gravity O2)* | Oxygen concentration | Analog |
| 5 | HC-SR04 | Lid-open detection | Digital (TRIG/ECHO) |
| 6 | 16x2 LCD + PCF8574 | Display | I²C |
| 7 | 2-channel relay module | Heater + fan switching | Digital |
| 8 | PTC heater / bulb | Heat source | Via relay |
| 9 | 12 V DC fan | Ventilation | Via relay |
| 10 | Buzzer, Green LED, Red LED | Alarms / status | Digital |
| 11 | 150 Ω resistor + 220 µF capacitor | Dust sensor LED circuit | Passive |

## 📍 Pin Map

| Signal | Pin | Dir | Signal | Pin | Dir |
|---|:-:|:-:|---|:-:|:-:|
| DHT22 DATA | `D2` | IN | Heater relay | `D8` | OUT |
| HC-SR04 TRIG | `D3` | OUT | Fan relay | `D9` | OUT |
| HC-SR04 ECHO | `D4` | IN | Buzzer | `D10` | OUT |
| Dust LED | `D7` | OUT | Green LED | `D11` | OUT |
| Dust Vo | `A1` | IN | Red LED | `D12` | OUT |
| O₂ sensor | `A0` | IN | LCD SDA / SCL | `A4` / `A5` | I²C |

> [!NOTE]
> Relays are **active-LOW** by default. If yours are active-HIGH, swap `RELAY_ON` / `RELAY_OFF` in the firmware.

<img src="assets/divider.svg" width="100%"/>

## ⚙️ Control Logic

| Condition | Response |
|---|---|
| `T < 36.2 °C` | 🔥 Heater **ON** |
| `T > 36.8 °C` | ❄️ Heater **OFF** |
| `Dust > 75 µg/m³` or `T ≥ 37.5 °C` | 🌀 Fan **ON** |
| `T > 37.8 °C` | 🚨 **ALARM** + heater force-off |
| `T < 35.5 °C` | 🚨 **ALARM** |
| `O₂ < 19.5 %` or `O₂ > 25 %` | 🚨 **ALARM** |
| Lid open `> 10 s` | 🚨 **ALARM** |

**Oxygen calibration**

```
O2(%) = 20.9 × ( V_sensor / V_baseline )
```

`V_baseline` is captured once at boot in clean air after a 5 s warm-up.

<img src="assets/divider.svg" width="100%"/>

## 🚀 Quick Start

**Libraries** (Arduino IDE → Library Manager)

```text
DHT sensor library        (Adafruit)
Adafruit Unified Sensor   (Adafruit)
LiquidCrystal I2C         (Frank de Brabander)
```

**Clone & flash**

```bash
git clone https://github.com/<your-username>/Smart-Infant-Incubator.git
cd Smart-Infant-Incubator

arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:uno firmware
arduino-cli upload  --fqbn arduino:avr:uno -p COMx firmware
```

> [!TIP]
> Boot the device in **clean air**. The O₂ sensor self-calibrates during the first 5 seconds.

<details>
<summary><b>📡 Telemetry format & Python live plot (click to expand)</b></summary>

<br/>

Serial output at `9600 baud`, one line per second:

```csv
temp_c,humidity_pct,dust_ugm3,o2_pct,distance_cm,heater,fan
36.4,52,18,20.9,12,1,0
```

```python
import serial, matplotlib.pyplot as plt

ser = serial.Serial("COM3", 9600)
temps = []
while len(temps) < 120:
    row = ser.readline().decode().strip().split(",")
    temps.append(float(row[0]))

plt.plot(temps); plt.title("Incubator Temperature")
plt.ylabel("°C"); plt.xlabel("seconds"); plt.grid(True); plt.show()
```

</details>

<details>
<summary><b>⚠️ Known limitations (click to expand)</b></summary>

<br/>

- Dust conversion is a datasheet approximation, not lab-calibrated.
- Hysteresis control causes small temperature ripple; PID would reduce it.
- Raw ME2-O2 output is very low-level, so an op-amp stage improves accuracy.
- Single temperature point, no skin-probe feedback.

</details>

<img src="assets/divider.svg" width="100%"/>

## 📁 Project Structure

```text
Smart-Infant-Incubator/
├── assets/
│   ├── banner.svg        # animated header
│   ├── dataflow.svg      # animated architecture
│   └── divider.svg       # animated divider
├── firmware/
│   └── incubator.ino     # main firmware
├── README.md
└── LICENSE
```

## 🗺️ Roadmap

- [x] Multi-sensor acquisition
- [x] Hysteresis thermal control
- [x] Alarm subsystem + safety cutoff
- [ ] ESP32 migration with Wi-Fi dashboard (MQTT / Blynk)
- [ ] Mobile push alerts (Telegram / WhatsApp)
- [ ] PID temperature controller
- [ ] SD-card data logging
- [ ] Infant weight monitoring (load cell)
- [ ] Phototherapy LED module

<img src="assets/divider.svg" width="100%"/>

## 👥 Team

<div align="center">

| Member | Role |
|---|---|
| **Your Name** | Firmware & Integration |
| **Teammate 1** | Circuit Design |
| **Teammate 2** | Testing & Documentation |
| **Teammate 3** | Mechanical Design |

**Supervisor:** *Dr. Name* &nbsp;·&nbsp; **ROBOTIX** · Faculty of Engineering

<br/>

### ⭐ If this project helped you, drop a star!

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&size=16&pause=1200&color=A78BFA&center=true&vCenter=true&width=520&lines=Engineered+with+care+for+the+smallest+patients;Thanks+for+visiting!+%F0%9F%91%B6" alt="footer"/>

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:22d3ee,100:a78bfa&height=120&section=footer" width="100%"/>

</div>
