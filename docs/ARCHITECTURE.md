# Hardware Architecture & First-Principles Engineering Trade-Offs

## 1. 4-Layer Controlled-Impedance PCB Stackup (1.0 mm FR4, ENIG)

| Layer | Copper / Dielectric | Function |
| :--- | :--- | :--- |
| **Layer 1 (`F.Cu`)** | 35 µm Cu (1 oz) | ESP32-S3, SIM7672S, QFN PMICs, TPS2051B, USBLC6-4SC6, 50 Ω CPWG RF feed |
| **Prepreg 1** | 0.20 mm FR4 (`Er = 4.5`) | 7628 weave controlled dielectric |
| **Layer 2 (`In1.Cu`)** | 35 µm Cu (1 oz) | Continuous solid GND reference plane framing the 38.5 × 31.5 mm battery pocket |
| **Core** | 0.40 mm FR4 (`Er = 4.5`) | Mechanical core |
| **Layer 3 (`In2.Cu`)** | 35 µm Cu (1 oz) | Split power polygons (`+3V8_MODEM`, `+3V3_SYS`, `VBUS_DOCK`) |
| **Prepreg 2** | 0.20 mm FR4 (`Er = 4.5`) | 7628 weave controlled dielectric |
| **Layer 4 (`B.Cu`)** | 35 µm Cu (1 oz) | OV2640 macro camera, D4 aiming LED, 1 W speaker, LRA haptic, 6× ENIG pogo pads (`TP1..TP6`) |

## 2. Eight Resolved Physical Contradictions

1. **4.5 mm Thickness vs. 500 mAh Battery:** Milled a 38.5 × 31.5 mm internal cutout (`Edge.Cuts`) lined with 0.1 mm Kapton tape so the 3.5 mm Li-Po pouch cell nests co-planar inside the PCB.
2. **2.5 A LTE Burst vs. Li-Po ESR:** Added dual 220 µF (`440 µF` total, `<35 mΩ` ESR) Panasonic POSCAP capacitors (`6TPB220M`) within 3 mm of `SIM7672S` power pins to prevent 3.4 V UVLO brownout resets.
3. **12.5-Hour Lecture Recording on 500 mAh:** Dynamic Frequency Scaling (DFS) downclocks the ESP32-S3 to 80 MHz (`14 mA`), buffering 64 KB SRAM PCM chunks for 4-second burst writes to 16 GB SD-NAND while the modem sleeps in 3GPP PSM.
4. **Octal PSRAM Pin Starvation:** `ESP32-S3-WROOM-1-N16R8` consumes GPIOs 33–37 internally; migrating SD-NAND from 4-bit to 1-bit SDIO (`GPIO 14/15/16` @ 40 MHz = 5 MB/s) freed 3 GPIOs for the magnetic pogo bus.
5. **Screenless QR Framing & NPCI Compliance:** 18 cm fixed-focus macro lens + white targeting LED (`D4`) + whisper audio readback + `ATECC608A` ECDSA P-256 hardware signing for parent-delegated NPCI UPI Circle mandates.
6. **Sub-1GHz LTE on Cutout PCB:** 50 Ω CPWG (`0.38 mm` width, `0.25 mm` gap) feeding a `Taoglas FXP73` flexible dipole adhered along the inner ABS shell perimeter.
7. **Uniform Friction Noise Rejection:** Dual bottom-ported `ICS-43434` MEMS mics spaced 31.2 mm apart run a spatial dipole beamformer rejecting chest/cloth rubbing noise by 14 dB.
8. **Paperclip-Proof Exposed Pogo Pads:** `TI TPS2051BDBVR` keeps `+3V3_POGO` at `0 V` until `TP5` dock presence is confirmed and clamps shorts at 500 mA in `<5 µs`; `ST USBLC6-4SC6` clamps `±15 kV` ESD; opposing N52 magnets (`N-Up` left, `S-Up` right) physically repel inverted attachment.
