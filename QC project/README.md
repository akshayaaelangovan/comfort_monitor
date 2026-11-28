# README

## 1. Project Overview
**Project Name:** Sensor Data over BLE  
**Version:** 1.0.0  
**Date:** 05-Nov-2025  
**Author(s):** Renesas QuickConnect Team  
**Contact:** https://www.renesas.com/en/support  
**Target MCU/MPU/Board:** Refer Section "Hardware Configuration"  

**Description:**
This application project showcases BLE connectivity use case. In this application, the RA MCU kit
will act as BLE peripheral and user's cellphone/tablet will act as BLE Central. In this application
project, RA MCU device will read sensor data through I2C interface and publish the sensor data
through DA14531/DA14535 BLE module.

---

## 2. Features and Use Cases
List the key use cases, features, or functions implemented:
- Real time sensor Data acquisition  
- BLE connectivity with Android / IOS Device  
- Sensor data visualization on the device  
- Serial debug using Jlink RTT  

---

## 3. System Architecture
**Software Architecture Diagram:**  
![Software Module Architecture](images/architecture.png)

**Key Software Blocks / Modules:**
| Module Name              |           Description            | Dependencies |       Notes        |
|--------------------------|----------------------------------|--------------|--------------------|
| `r_ioport`               | I/O Port Instance                | BSP          | Configured via FSP |
| `r_gpt`                  | General PWM Timer                | BSP          | Configured via FSP |
| `rm_ble_abs_gtl`         | GTL BLE Abstraction Layer        | BSP          | Configured via FSP |
| `rm_freertos_port`       | FreeRTOS Port                    | FreeRTOS     |                    |
| `sensor_thread`          | Application task for sensor read | FreeRTOS     | Priority 1         |
| `ble_thread`             | Application task for BLE         | FreeRTOS     | Priority 2         |
| `rm_threadx_port`        | AzureRTOS Port                   | AzureRTOS    |                    |
| `sensor_thread`          | Application task for sensor read | AzureRTOS    | Priority 1         |
| `ble_thread`             | Application task for BLE         | AzureRTOS    | Priority 1         |

---

## 4. Hardware Configuration
**Target Board:**  
> AIK-RA6M3  
AIK-RA4E1  
BGK-RA6E2  
CK-RA6M5  
EK-RA2E1  
EK-RA2L1  
EK-RA4E2  
EK-RA4M2  
EK-RA4M3  
EK-RA6E2  
EK-RA6M3  
EK-RA6M4  
EK-RA6M5  
EK-RA8D1  
EK-RA8M1  
EK-RA2L2  
FPB-RA6E2  
FPB-RA4E2  
FPB-RA8E1  
FPB-RA0E2  

**Required Hardware Components:**
|  Component   |  Interface |    Description     |
|--------------|------------|--------------------|
| MCU Board    | -          | Main controller    |
| Sensor       | -          | Sensor             |
| Connectivity | UART       | BLE Module         |
| Power Supply | 5V         | USB or DC input    |

**Jumpers / Switch Settings:**  

---

## 5. Software Configuration
**SDK / Package Version:**  
> FSP v5.9.0

**RTOS (if used):**  
> Baremetal  
Freertos V11.1.0  
AzureRTOS V6.4.0  

**Compiler Settings:**  
- Optimization level: `-O2`  
- Language standard : `C99`  

**Project Dependencies:**  
| Dependency  | Version  |        Purpose       |
|-------------|----------|----------------------|
| FSP         | 5.9.0    | Device drivers & BSP |
| FreeRTOS    | 11.1.0   | RTOS kernel          |
| AzureRTOS   | 6.4.0    | RTOS kernel          |
| SEGGER RTT  | 8.10     | Debug logging        |

---

## 6. Project Structure
```
project_root/
─ ra/                 # BSP and FSP Source
─ ra_gen/             # Generated code from RA configuration editor
─ src/                # Application and Middleware source files
─ Debug/              # Build artifacts
─ ra_cfg/             # FSP or peripheral configuration files
─ scripts/            # Optional build or flash scripts
```

---

## 7. Build and Run Instructions
**Build Steps:**
1. Open project in QuickConnect Studio.
2. Drag and drop required peripherals from the tool pallette.
2. Build the project.
3. Check for successful build output in `/Debug/` folder.

**Flashing Steps:**
1. Connect the board via USB or J-Link.
2. Power on the board.
3. Flash the `.srec` file using [Segger JFlash Lite / QCS Direct Debug].
4. Reset the board.

**Running the Demo:**
1. At this stage, the MCU kit will start BLE Advertising packet and the green LED will blink.
2. Open the Quick-Connect Mobile Sandbox application on cellphone/tablet, scan for BLE device and connect to RA MCU Kit.
3. After connection to the BLE peripheral, user can check the sensor data published on the mobile application.

---

## 8. Troubleshooting  
- Green LED not blinking:
    - Ensure proper connection of the Sensor interposer. The sticker should be positioned on the bottom side.
- Nothing is displaying on the Quick-Connect Mobile Sandbox:
    - Verify if your US159-DA14531EVZ/US159-DA14535EVZ is equipped with the latest DA14531-GTL-FSP firmware/DA14535-GTL-FSP firmware. (Refer to "US159-DA14531EVZ Firmware Upgrade" for instructions).

---

## 9. References and Documentation
- [FSP Documentation](https://www.renesas.com/en/document/mas/renesas-flexible-software-package-fsp-v610-users-manual)  
- [Apple Store Quick-Connect Mobile Sandbox](https://apps.apple.com/us/app/quick-connect-mobile-sandbox/id6448645028)
- [Google Play Quick-Connect Mobile Sandbox](https://play.google.com/store/apps/details?id=com.renesas.sst.qcsandbox&pli=1)
- [US159-DA14531EVZ Firmware Upgrade](https://lpccs-docs.renesas.com/US159-DA14531EVZ_Firmware_Upgrade/index.html)
- [J-Link / J-Trace Downloads](https://www.segger.com/downloads/jlink/)
- [Interposer Board for Pmod™ Type 2A/3A to 6A](https://www.renesas.com/us/en/products/microcontrollers-microprocessorsus082-interpevz-interposer-board-pmod-type-2a3a-6a-renesas-quick-connect-iot)

---

## 10. License
> Please refer the LICENSE.md in the project root folder

---

## 11. Revision History
| Version  |    Date    | Author                    |   Description   |
|----------|------------|---------------------------|-----------------|
| 1.0.0    | 2025-11-03 | Renesas QuickConnect Team | Initial release |