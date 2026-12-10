## Hardware Connections (Arduino Uno)

**1. Power & Ground (Shared Breadboard Rails)**
- Connect Arduino `5V` to the breadboard `+` rail.
- Connect Arduino `GND` to the breadboard `-` rail.

**2. 16x2 I2C LCD Display**
- `VCC` -> `5V`
- `GND` -> `GND`
- `SDA` -> `A4`
- `SCL` -> `A5`

**3. pH Sensor Module**
- `VCC` -> `5V`
- `GND` -> `GND`
- `PO` (Signal) -> `A0`

**4. TDS Sensor Module**
- `VCC` -> `5V`
- `GND` -> `GND`
- `A` (Signal) -> `A1`

**5. Electrodes**
- `Electrode 1 (E1)` -> `A2`
- `Electrode 2 (E2)` -> `A3`
- `Reference Electrode` -> `GND`

> **Note for Arduino Uno:** Since `A4` and `A5` are occupied by the I2C LCD (`SDA`/`SCL`), only 4 analog pins (`A0`–`A3`) remain free. To add `E3` and `E4` on an Uno, connect an **ADS1115 I2C ADC module** to `A4`/`A5` alongside the LCD.
