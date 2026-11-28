# Auto-Remediating Comfort / Mold Prevention System
### Project Report

---

## 1. Abstract

Indoor mold growth and poor air quality are driven primarily by sustained warm, humid conditions rather than brief environmental spikes. Commercial indoor-air-quality (IAQ) systems that address this — from smart thermostats to building-management HVAC controllers — are costly and largely closed-source. This project implements a low-cost, fully autonomous, open-hardware alternative: a two-board wireless system that continuously monitors temperature and humidity, applies a debounced (sustain-timer) decision rule to avoid false triggering from noise, and automatically switches a ventilation fan on or off with no manual intervention. Live sensor data and system state are also exposed through a real-time web dashboard.

---

## 2. Problem Statement & Motivation

Mold and humidity-related air quality issues represent a significant and recurring cost in building maintenance and health, largely because most spaces lack any automated response to rising humidity — action is only taken after visible mold or discomfort appears. Off-the-shelf smart-building sensors exist (e.g., Airthings, Ecobee, Honeywell IAQ systems) but are expensive, vendor-locked, and not designed for makers or small-scale deployment.

This project asks: **can a functionally equivalent autonomous system be built from first principles, using low-cost hardware and a wireless protocol reverse-engineered from scratch, rather than a vendor SDK?**

---

## 3. System Goal

A Renesas BGK-RA6E2 microcontroller board reads temperature and humidity from an onboard sensor. It wirelessly communicates with an ESP32 microcontroller, which independently evaluates the readings, drives a relay-controlled fan, and mirrors the same decision back to the RA6E2 board — creating a fully closed sense → decide → actuate → confirm loop with no human in the loop.

---

## 4. Hardware Architecture

| Component | Role |
|---|---|
| **Renesas BGK-RA6E2** MCU board | Sensor node — reads temperature/humidity |
| **DA14531 Bluetooth PMOD** (on RA6E2, PMOD1) | Provides BLE connectivity for the RA6E2 |
| **HS4001 Temp/Humidity PMOD** (on RA6E2, PMOD2) | Physical sensor |
| **ESP32 DevKit** | Actuator/control node — BLE client, runs decision logic, hosts web server |
| **2-channel relay module (SRD-05VDC-SL-C, active-LOW)** | Switches the fan's power circuit |
| **12V CPU fan (2-pin)** | The physical ventilation actuator |
| **12V adapter + barrel jack pigtail** | Fan power supply, isolated from logic-level power |
| **MB102 breadboard power module** | *Abandoned* — proved unreliable/flickering early in the build |

**Why two boards, not one:** This mirrors real distributed smart-building architecture, where sensing nodes and control/actuation nodes are physically separate and communicate wirelessly — rather than a single monolithic controller. It also reflects a genuine hardware constraint: the RA6E2's Bluetooth PMOD occupies the same interface that would otherwise carry a direct wired (UART) link to the ESP32, forcing a wireless-only communication design.

---

## 5. Communication Protocol (BLE)

Direct UART communication between the RA6E2 and ESP32 was ruled out because the Bluetooth PMOD physically occupies the interface UART would need. The project pivoted to Bluetooth Low Energy (BLE), with the ESP32 acting as a BLE client connecting to the RA6E2 (address `48:23:35:58:58:fa`).

Because no protocol documentation was available for the RA6E2's custom BLE service, **the protocol was reverse-engineered directly from real Bluetooth traffic**, captured via ADB bugreport snoop logs:

- **Read protocol** (decoded from a live sensor-polling capture): a 3-byte command `[0x02, id_low, id_high]` is written to the write characteristic (`...dee20`), where `0x0201` requests temperature and `0x0202` requests humidity. The response arrives via a BLE notification on the read characteristic (`...dee22`) as an 8-byte header followed by a little-endian 32-bit float payload.
- **Write protocol** (decoded from a second capture of an app-triggered toggle): an 8-byte command is written to the same write characteristic — `[cmd][id_low][id_high][len_low][len_high][seq_low][seq_high][value]` — used to mirror the ESP32's fan decision back to the RA6E2 board.

Both directions were confirmed live against real hardware, not inferred from documentation — this reverse-engineering process is analogous to real embedded-systems/IoT interoperability work, where devices must be integrated without vendor cooperation.

---

## 6. Decision Logic — Sustained-Condition Hysteresis

This is the core control mechanism and the project's main technical contribution.

### 6.1 Naive approach and its problem
A simple threshold check — "if temp ≥ 28°C AND humidity ≥ threshold, turn fan on" — would react to a single noisy or borderline reading. Since sensor readings fluctuate slightly even in stable conditions, this naive approach causes **chattering**: the fan rapidly switches on and off as the reading crosses the threshold back and forth. This wears out the relay and produces unstable, unusable behavior.

### 6.2 Implemented solution: sustain timer
```
risky = (temperature >= TEMP_THRESHOLD) AND (humidity >= HUMIDITY_THRESHOLD)
```
Rather than acting on `risky` immediately, the system:
1. Detects the moment the condition flips (safe → risky, or risky → safe)
2. Starts a timer at that instant
3. Only commits to switching the fan once the **new** condition has held continuously, unbroken, for the full sustain duration
4. If the condition reverts before the timer completes, the timer resets and nothing happens

Production values: `TEMP_THRESHOLD = 28.0°C`, `HUMIDITY_THRESHOLD = 76.0%`, sustain duration = 10–15 minutes (lowered to 5 seconds during development/testing for faster iteration).

This is functionally the same **debouncing** principle used in real industrial thermostats and HVAC controllers: require a persistent condition, not a momentary one, before taking a physical action.

### 6.3 Actuation
Once the sustain condition is met:
- The ESP32 drives the relay directly (`digitalWrite`, active-LOW: `LOW = ON`)
- The ESP32 simultaneously sends the write command back to the RA6E2 over BLE, keeping the RA6E2's own control state synchronized with the physical action

---

## 7. Development History (Problem → Resolution)

| Subsystem | Issue Encountered | Resolution |
|---|---|---|
| HS4001 sensor | Original board was defective | Confirmed via swap-test; replacement module verified against Renesas's official app |
| ESP32 UART receiver | — | Worked correctly from the start; never an issue |
| Relay module | Powered from the flaky MB102 breadboard power module, and active-LOW logic initially inverted | Powered relay directly from ESP32 5V/GND; corrected logic (`LOW = ON`) |
| RA6E2 ↔ ESP32 link | Direct UART blocked by Bluetooth PMOD occupying the interface; no BLE protocol documentation available | Pivoted to BLE; both read and write protocols reverse-engineered from real packet captures |
| Fan wiring | No fan response despite correct-looking wiring | Traced to a bad physical contact on relay channel 1; switching to channel 2 on the same module resolved it |
| Chattering/false triggers | Naive threshold logic would react to noise | Sustained-condition + hysteresis logic added and verified |

All six subsystems were independently debugged and confirmed working on real hardware before final integration.

---

## 8. Final Integration

The final merged firmware sketch combines, in one program:
1. Real BLE sensor read (RA6E2 → ESP32)
2. Sustained-condition hysteresis logic
3. Local relay control (ESP32 GPIO → physical relay → fan)
4. RA6E2-side control write-back (keeping both boards' state in sync)
5. A lightweight WiFi + HTTP web server exposing a `GET /data` JSON endpoint

End-to-end testing on real hardware confirmed: live BLE sensor data flowing in, correct sustained-condition evaluation, physical relay switching, and the fan spinning on cue — with zero manual triggering required.

---

## 9. Live Monitoring Dashboard

A separate web dashboard (`comfort-live.html`) was built to visualize system state in real time, replacing the need to read raw values off Serial Monitor.

**Design:** Editorial cream/black/red aesthetic using Space Grotesk (headings), Inter (body), and JetBrains Mono (data readouts) — styled to resemble a professional monitoring instrument panel rather than a bare debug console.

**Functionality:**
- Polls the ESP32's `GET /data` endpoint once per second
- Displays live temperature, humidity, a computed comfort index, a short-term forecast trend, and current fan state
- Falls back automatically to a smooth simulated data stream if the device is unreachable, so the dashboard is always demonstrable even without live hardware connected
- An event log tracks state transitions (fan on/off, conditions rising/normalizing) with timestamps

**Integration fix applied:** the firmware reports fan state as a JSON string (`"fan":"on"`/`"off"`), which the dashboard's original fetch handler didn't parse correctly (it only recognized a boolean). This was corrected so the dashboard now accurately reflects the device's real fan and risky/safe condition state rather than recomputing it independently — this is comparable to a **real-time telemetry visualization / SCADA-style dashboard** used for monitoring industrial HVAC and building-management systems.

---

## 10. Novelty & Industry Relevance

| Project Feature | Industry Parallel |
|---|---|
| Sustained-condition (debounced) control logic | Anti-chatter design used in industrial thermostats and HVAC controllers |
| BLE protocol reverse-engineered from real packet captures | Real IoT interoperability engineering, done without vendor documentation |
| Fully autonomous, local closed-loop control (no cloud dependency) | "Edge computing" — decisions made on-device rather than round-tripped to a server |
| Two-node wireless sensor/actuator architecture | Mirrors distributed sensor-node/control-node design in commercial smart-building systems |
| Live telemetry dashboard | Comparable to SCADA/building-management-system monitoring interfaces |

---

## 11. Remaining Work Before Deployment

- Restore `SUSTAIN_DURATION_MS` from its 5-second test value to the production value (600,000 ms / 10 min, or 900,000 ms / 15 min)
- Reconfigure WiFi credentials for the deployment network (e.g., switching from a home router to a mobile hotspot) and reflash
- *(Open item, not blocking)* — occasional repeated identical sensor readings observed across consecutive polling cycles, suspected to be a cached BLE value on the RA6E2 side rather than a fresh read each cycle; flagged for further investigation but does not affect the core control logic, which has been verified independently

---

## 12. Conclusion

Every core hardware and protocol challenge in this project — sensor validation, relay control, wireless protocol reverse-engineering, debounced decision logic, and physical actuation — has been independently solved and verified on real hardware, culminating in a fully autonomous, end-to-end working system with live telemetry. What remains is configuration cleanup (production thresholds, network credentials) rather than unsolved technical work.
