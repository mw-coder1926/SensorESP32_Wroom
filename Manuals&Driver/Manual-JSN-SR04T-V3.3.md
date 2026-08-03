# JSN-SR04T-V3.3 Waterproof Ultrasonic Sensor Module

## 📚 Table of Contents
- [Overview](#overview)
- [Specifications](#specifications)
- [Operating Modes](#operating-modes)
  - [Mode 0 – Pulse Width Output](#mode-0--pulse-width-output)
  - [Mode 1 – UART Automatic Output](#mode-1--uart-automatic-output)
  - [Mode 2 – UART Controlled Output](#mode-2--uart-controlled-output)
  - [Mode 3 – Switch Output](#mode-3--switch-output)
- [Mode Selection](#mode-selection)

---

## 🌟 Overview
The JSN-SR04T-V3.3 is a waterproof ultrasonic distance sensor designed for non-contact measurement in harsh environments. It integrates a transceiver and control circuit, offering multiple output modes and high precision.

---

## 📐 Specifications

| Parameter               | Value                          |
|------------------------|--------------------------------|
| Working Voltage        | DC 3.0–5.5V                    |
| Current Consumption    | < 8 mA                         |
| Frequency              | 40 kHz                         |
| Measuring Range        | 21 cm – 600 cm                 |
| Accuracy               | ±1 cm                          |
| Resolution             | 3 mm                           |
| Measuring Angle        | 75°                            |
| Trigger Signal         | TTL pulse > 20 µs or UART cmd |
| Output Signal          | Pulse width or TTL             |
| Operating Temp         | -20°C to +70°C                 |
| Probe Material         | Aluminum                       |
| Lead Wire Length       | 2500 ± 50 mm                   |

---

## ⚙️ Operating Modes

### Mode 0 – Pulse Width Output
- **Trigger**: TTL pulse ≥ 20 µs on TRIG pin
- **Output**: Echo pulse width on ECHO pin
- **Distance Calculation**:
  - `Distance (cm) = Time (µs) / 58`
  - `Distance = (High Level Time × 340 m/s) / 2`
- **Use Case**: Compatible with Arduino digital I/O

### Mode 1 – UART Automatic Output
- **Trigger**: None (auto every 100 ms)
- **Output**: Hexadecimal distance via TX pin
- **Example**: `FF 07 A1 A7` → 1953 mm
- **Use Case**: Continuous monitoring via serial

### Mode 2 – UART Controlled Output
- **Trigger**: Send `0x55` to RX pin
- **Output**: Hexadecimal distance via TX pin
- **Cycle**: ≥ 60 ms between commands
- **Use Case**: Controlled measurement timing

### Mode 3 – Switch Output
- **Trigger**: Internal measurement every 200 ms
- **Output**: HIGH if distance < threshold (default 1.5 m), LOW otherwise
- **Note**: Echo pin is signal-only; use transistor for relay
- **Use Case**: Proximity detection or alarms

---

## 🛠️ Mode Selection

The module supports two configuration methods:

### 1. **Resistor-Based Selection**
| Mode   | Resistor Value | Description                      |
|--------|----------------|----------------------------------|
| Mode 0 | None/Open      | Default pulse width output       |
| Mode 1 | 47KΩ           | UART automatic output            |
| Mode 2 | 120KΩ          | UART controlled output           |
| Mode 3 | 470KΩ          | Switch output                    |

### 2. **Bridge Shorting (Onboard Jumpers)**
- The board includes **three solder bridges** labeled for each mode.
- **To activate a mode**: Short the corresponding bridge.
- **If all bridges are open**: Module defaults to **Mode 0**.

---
