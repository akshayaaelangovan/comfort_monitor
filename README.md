# Auto-Remediating Comfort / Mold Prevention System

A two-board wireless system that watches temperature and humidity, and automatically turns a fan on when warm, humid conditions last for a while (not just a brief spike). When the air is fine again, it turns the fan off by itself. No buttons, no manual control.

## How it works

1. **Renesas BGK-RA6E2** reads temperature and humidity from an HS4001 sensor.
2. The **ESP32** connects to it over Bluetooth Low Energy (BLE) and asks for new readings every 3 seconds.
3. The ESP32 checks whether conditions are "risky" (temperature AND humidity both above their thresholds).
4. Only if the risky (or safe) condition holds for the full sustain time does the ESP32 switch the **relay**, which powers the **12V fan**.
5. The ESP32 also writes the fan state back to the RA6E2 over BLE.

The sustain timer is what stops the fan from rapidly switching on and off when a reading hovers around the threshold.

## Hardware

| Part | Role |
|---|---|
| Renesas BGK-RA6E2 | Sensor node |
| DA14531 Bluetooth PMOD (PMOD1) | BLE for the RA6E2 |
| HS4001 temp/humidity PMOD (PMOD2) | Sensor |
| ESP32 DevKit | Controller (BLE client) |
| 2-channel relay module (active-LOW) | Switches the fan |
| 12V DC fan + 12V adapter | Fan and its separate power |

### Wiring

- ESP32 5V / GND to relay VCC / GND, ESP32 GPIO 26 to the relay IN pin.
- 12V adapter (+) to relay **COM**, relay **NO** to fan (+).
- Fan (-) straight to 12V adapter (-). It does not go through the relay.
- The relay is **active-LOW**: LOW = fan ON, HIGH = fan OFF.
- The logic side (ESP32, 5V) and the fan side (12V) are only connected through the relay contacts.

## BLE protocol (reverse-engineered)

Decoded from real Bluetooth snoop logs captured while the official Renesas app was running. The raw capture is in `ble-captures/`.

- Device: `US000-QCS`, address `48:23:35:58:58:fa`
- Write characteristic: `...dee20`
- Notify characteristic: `...dee22` (subscribe to notifications first)

**Read a value:** write 3 bytes to `dee20`: `[0x02, id_low, id_high]`

| ID | Value |
|---|---|
| `0x0201` | Temperature |
| `0x0202` | Humidity |
| `0x0000` | Full JSON schema |

The reply arrives as a notification on `dee22`: an 8-byte header (command echo, ID echo, length, sequence) followed by a little-endian 32-bit float.

**Write a value (fan/LED control, ID `0x0100`):** write 8 bytes to `dee20`:

```
[0x01] [0x00 0x01] [0x01 0x00] [0x00 0x00] [0x01 or 0x00]
 cmd     id=0x0100   length=1     seq        ON / OFF
```

## Repository layout

```
firmware/
  comfort_system_final/   Main sketch: BLE read + sustain logic + relay + write-back
  ble_sensor_read/        BLE sensor read only (for testing the link)
  ble_fan_write/          Fan control write command only
dashboard/                Dashboard (HTML)
docs/                     Technical documentation and project report
ble-captures/             Bluetooth snoop log used to decode the protocol
```

## Setup

1. Install the **NimBLE-Arduino** library in Arduino IDE.
2. Select board **ESP32 Dev Module**.
3. Open `firmware/comfort_system_final/comfort_system_final.ino`.
4. Check the settings at the top of the file:

```cpp
const float TEMP_THRESHOLD = 28.0;           // Celsius
const float HUMIDITY_THRESHOLD = 76.0;       // percent
const unsigned long SUSTAIN_DURATION_MS = 600000UL; // 10 minutes
```

   Use small values (for example 5000 ms) while testing, then switch back to real values.
5. Upload, then open Serial Monitor at **115200 baud**.

**Before you run it:** make sure nothing else is connected to the RA6E2. It only accepts one BLE connection at a time, so a phone or a second ESP32 can block the connection.

If you use a version with WiFi, put your own network details in the code and never commit real credentials to the repo.

## Known issue

Sometimes the same sensor value shows up in a few polling cycles in a row. It is probably a cached value on the RA6E2 side. It does not affect the fan control logic.

## Documentation

- `docs/Technical_Documentation_Comfort_System.docx`: full technical write-up with block diagram
- `docs/Project_Report_Auto_Remediating_Comfort_Mold_System.md`: project report
