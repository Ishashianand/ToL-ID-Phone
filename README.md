# ToL ID Phone — Ultra-Slim Screenless Cellular Focus Wearable & Modular Robotics Brain

![Status](https://img.shields.io/badge/Status-Hardware%20Architecture%20%26%20Firmware%20v4.0-155835)
![MCU](https://img.shields.io/badge/MCU-ESP32--S3--WROOM--1--N16R8-0369A1)
![Cellular](https://img.shields.io/badge/Cellular-SIMCom%20SIM7672S%204G%20VoLTE%20%2B%20GNSS-B45309)
![PCB](https://img.shields.io/badge/PCB-4--Layer%201.0mm%20ENIG%20CR80%20Badge-7C3AED)
![License](https://img.shields.io/badge/License-MIT-475569)

**ToL ID Phone** is a full-stack embedded hardware and AI wearable architecture engineered in the exact footprint of a standard **CR80 school ID card (`85.6 × 54.0 × 4.5 mm`)**.

Designed to combat student screen addiction while preserving real-world agency, it operates as a **100% screenless "Focus Phone" during school hours** (promoting listening, speaking, and mental calculation) and transforms via a **6-pin magnetic pogo-pin bus** and **BLE 5.0 / Wi-Fi** into a **modular robotics controller (LUXROBO MODI+ compatible)** and a **home visual AI study tutor** with a detachable magnetic display.

> **Project Maturity & Engineering Transparency:** This repository contains the complete pre-fabrication hardware architecture, 4-layer PCB design rules, 37-item verified BOM, 3D-printable STL enclosures, and ESP-IDF v5.1+ FreeRTOS firmware (`v4.0`) prepared for Stage-1 bench mule validation and 5-unit SMT prototyping.

---

## Core Engineering Highlights

- **Ultra-Slim Flush-Battery 4-Layer PCB (`85.6 × 54.0 × 1.0 mm`):** Milled `38.5 × 31.5 mm` internal board cutout (`Edge.Cuts`) allows a 3.5 mm-thin `500 mAh 3C` Li-Po cell to sit co-planar inside the PCB, keeping total enclosed thickness at **4.5 mm**.
- **Standalone 4G LTE Cat-1 VoLTE & GNSS Safety:** Powered by a **SIMCom SIM7672S** modem backed by a **440 µF ultra-low-ESR (`<35 mΩ`) Panasonic POSCAP surge bank** to eliminate 2.5 A LTE transmit brownouts on Indian networks (Reliance Jio IMS VoLTE / Airtel).
- **Screenless Canteen UPI Circle Payments (`<2.2 s`):** Combines an 18 cm macro-tuned **OmniVision OV2640** camera, white optical aiming LED, whisper audio readback, and a **Microchip ATECC608A** ECDSA P-256 hardware crypto vault.
- **12.5-Hour Classroom Lecture Capture:** Dual bottom-ported **TDK ICS-43434** MEMS microphones (31.2 mm spatial dipole spacing rejecting uniform rubbing noise by 14 dB) paired with **80 MHz Dynamic Frequency Scaling** and burst writes over **1-bit 40 MHz SDIO** to **16 GB SD-NAND**.
- **Paperclip-Proof 6-Pin Magnetic Pogo Bus (`TP1..TP6`):** Protected by a **TI TPS2051BDBVR** 500 mA current-limiting switch (`<5 µs` short cutoff), **ST USBLC6-4SC6** (`±15 kV` ESD array), and reverse-polarity **N52 Neodymium magnets** (`N-Up` left, `S-Up` right).
- **Dual-Mode Modular Robotics & Detachable Home Display:** Connects either **100% wirelessly** (BLE 5.0 Tap-to-Pair `RSSI > -45 dBm` + 20 Hz `LSM6DSOX` IMU tilt-to-steer to **LUXROBO MODI+**) or **physically via 6-pin pogo** (`<2 ms` CAN 2.0B / 400 kHz I2C) for custom ₹120 **WCH CH32V003** STEM blocks and a snap-on home study display (`ST7789` IPS / `SSD1306` OLED) for `1600 × 1200` UXGA breadboard & homework AI debugging.

---

## System Connectivity Architecture

![ToL ID Phone System Connectivity Hub](docs/images/system_connectivity_hub.png)

## End-to-End Feature Workflows

![ToL ID Phone Feature Workflows Blueprint](docs/images/feature_workflows_blueprint.png)

---

## Key Hardware Trade-Offs Solved

| Engineering Challenge | Root Physical Failure Mode | Engineered Hardware Solution |
| :--- | :--- | :--- |
| **Badge Thickness vs. Battery** | Stacking a 3.5 mm Li-Po over a 1.0 mm PCB yields a 9.5 mm brick | Milled `38.5 × 31.5 mm` Kapton-lined PCB pocket for flush co-planar nesting |
| **LTE 2.5 A Surge vs. Cell ESR** | `200 mΩ` Li-Po ESR drops `0.45 V` during TX, tripping 3.4 V UVLO | Dual `220 µF` (`440 µF` total, `<35 mΩ`) Panasonic POSCAPs within 3 mm of modem |
| **12h Recording on 500 mAh** | 240 MHz MCU + LTE idle draws `91 mA` (~5.4h battery life) | 80 MHz DFS (`14 mA`) + 4s SRAM-to-SD-NAND bursts + 3GPP PSM (`38 mA` avg = `12.5h`) |
| **Octal PSRAM Pin Starvation** | 8 MB Octal PSRAM reserves GPIOs 33–37 internally (3-pin deficit) | Switched 16 GB SD-NAND to 1-bit SDIO (`GPIO 14/15/16` @ 40 MHz = 5 MB/s) |
| **Exposed Pogo Pads in Pocket** | Metal coins/paperclips shorting pogo pads risk Li-Po thermal runaway | `TPS2051B` keeps `+3V3_POGO` OFF until `TP5` detect; `<5 µs` clamp + opposing N52 magnets |

---

## Repository Structure

```text
tol-id-phone/
├── README.md                          # Project overview, architecture & quick start
├── LICENSE                            # MIT License
├── docs/
│   ├── ARCHITECTURE.md                # 4-layer stackup, RF CPWG rules & 8 resolved trade-offs
│   ├── BENCH_PROTOTYPE_GUIDE.md       # ₹4,500 breadboard mule & Jio VoLTE AT-command checklist
│   └── images/                        # High-resolution workflow & connectivity blueprints
├── hardware/
│   ├── bom/tol_id_phone_bom.csv       # Verified 37-item BOM with MPNs & USD/INR pricing
│   ├── kicad/README.md                # 4-layer ENIG fabrication specs (JLCPCB / LionCircuits)
│   └── cad_3d/                        # Watertight 3D-printable STL shells (Badge, Dock, Display)
└── firmware/
    ├── CMakeLists.txt                 # ESP-IDF v5.1+ FreeRTOS project root
    ├── sdkconfig.defaults             # ESP32-S3 16MB Flash + 8MB Octal PSRAM + NimBLE config
    └── main/main.c                    # Dual-core Pogo Hot-Swap Manager & BLE MODI+ controller
```

---

## Bill of Materials & Cost Summary

Full itemized MPNs are available in [`hardware/bom/tol_id_phone_bom.csv`](hardware/bom/tol_id_phone_bom.csv).

- **Wearable Badge Prototype BOM (1–5 Units):** `$56.75` (~₹4,767)
- **Wearable Badge Volume BOM (5,000 Units):** `$31.54` (~₹2,649)
- **Optional Smart Carrier Robotics Bridge Add-On:** `$3.95` (~₹332) prototype / `$1.89` (~₹159) at 5k volume

---

## Quick Start (Firmware Build)

Requires **Espressif ESP-IDF v5.1+**:

```bash
cd firmware
idf.py set-target esp32s3
idf.py build
idf.py -p /dev/ttyACM0 flash monitor
```

---

## Author

**Shashi Anand** — B.Tech in Electrical & Electronics Engineering (EEE) | Embedded Hardware & AI Systems Developer
