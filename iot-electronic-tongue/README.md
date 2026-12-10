# IoT-Based Electronic Tongue (E-Tongue)

An Arduino-based multi-sensor liquid analysis and taste-profiling prototype. The system acquires analog signals from pH, Total Dissolved Solids (TDS), and a 4-electrode array to classify liquid samples (such as Amla, Lemon Water, and Neutral Water) and outputs live readings via a 16x2 I2C LCD and UART/Bluetooth serial telemetry.

---

## Key Features
* **Multi-Parameter Sensing:** Simultaneously reads pH, TDS (ppm), and 4 differential electrode potentials (`E1`–`E4`).
* **Real-Time Classification:** Rule-based taste and sample identification (`Sour`, `Astringent`, `Neutral`).
* **Dual Output Interface:** Displays live sample classification on a 16x2 I2C LCD (`0x27`) while streaming formatted telemetry at `9600 baud` over UART / HC-05 Bluetooth.
* **Polynomial TDS Compensation:** Applies a third-order polynomial conversion curve to translate raw analog voltages into parts-per-million (ppm) readings.

---

## Hardware Requirements
* **Microcontroller:** Arduino Uno (ATmega328P)
* **Sensors:**
  * Analog pH Sensor Module
  * Analog TDS Sensor Module
  * 4-Channel Multi-Electrode Array (`E1`–`E4`)
* **Display & Communication:**
  * 16x2 Character LCD with I2C Backpack (Address: `0x27`)
  * HC-05 Bluetooth Module (Optional for wireless serial telemetry)

---

## Pinout Configuration

| Component / Signal | Arduino Uno Pin | Notes |
| :--- | :--- | :--- |
| **pH Sensor (`AO`)** | `A0` | 0–5V Analog Input |
| **TDS Sensor (`AO`)** | `A1` | 0–5V Analog Input |
| **Electrode 1 (`E1`)** | `A2` | Analog Input |
| **Electrode 2 (`E2`)** | `A3` | Analog Input |
| **Electrode 3 (`E3`)** | `A4` | *Note: Shared with I2C SDA on Uno* |
| **Electrode 4 (`E4`)** | `A5` | *Note: Shared with I2C SCL on Uno* |
| **I2C LCD (`SDA`)** | `A4` (or dedicated `SDA` pin) | I2C Data Line |
| **I2C LCD (`SCL`)** | `A5` (or dedicated `SCL` pin) | I2C Clock Line |
| **HC-05 `TX` / `RX`** | `D0 (RX)` / `D1 (TX)` | `9600 baud` UART (Disconnect during USB upload) |

> **Hardware Note (ATmega328P Pin Mapping):** On the Arduino Uno, pins `A4` and `A5` are internally tied to the hardware `SDA` and `SCL` lines. When using the I2C LCD alongside all four electrodes simultaneously, route `E3` and `E4` through an analog multiplexer (e.g., CD74HC4067) or migrate to an Arduino Mega / ESP32 with separate ADC channels.

---

## Classification Thresholds

| Sample Identified | Taste Profile | pH Range | TDS (ppm) | Electrode Condition |
| :--- | :--- | :--- | :--- | :--- |
| **Amla** | Sour, Astringent | `2.5 – 3.5` | `< 600` | `E1 > 1.0V` and `E2 < 2.0V` |
| **Normal Water** | Neutral | `6.8 – 7.1` | `< 390` | `E3 > 1.5V` |
| **Lemon Water** | Sour | `4.5 – 5.5` | `> 1000` | `E4 > 1.2V` |

---

## Getting Started

### 1. Required Libraries
Install the following library via the Arduino IDE Library Manager (`Sketch → Include Library → Manage Libraries`):
* `LiquidCrystal I2C` by Frank de Brabander (or compatible I2C LCD library)

### 2. Flashing the Firmware
1. Open `firmware/e_tongue_firmware/e_tongue_firmware.ino` in the **Arduino IDE**.
2. Select **Board:** `Arduino Uno` and the corresponding **COM Port**.
3. If using an HC-05 Bluetooth module on `D0`/`D1`, temporarily disconnect its `RX`/`TX` jumpers before uploading.
4. Click **Upload** and open the Serial Monitor at **`9600 baud`**.

---

## Sample Serial Output
```text
================================
pH: 3.12 | TDS: 420 ppm
E1: 1.45 V  E2: 1.10 V
E3: 0.85 V  E4: 0.92 V
Herb Detected: Amla
Taste Profile: Sour, Astringent
================================