# Stage-1 Bench Prototype ("Mule") Bring-Up Guide

Before paying for custom 4-layer ENIG PCB fabrication, validate the firmware and cellular carrier stack on a breadboard rig (~₹4,500 / $54):

1. **Recommended 4G VoLTE Bench Mule:** `ESP32-S3-DevKitC-1-N16R8` + `SIMCom A7672S / SIM7672S` breakout (or `LILYGO T-A7670G`) + `OV2640` camera + `MAX98357A` amp + `ICS-43434` MEMS mic.
2. **India Reliance Jio VoLTE Provisioning Checklist:**
   ```text
   AT+CGDCONT=1,"IP","jionet"
   AT+CGDCONT=2,"IMS","ims"
   AT+CIREG=1
   ATD+91XXXXXXXXXX;
   ```
3. **Wireless LUXROBO MODI+ Test:** Flash `firmware/main/main.c` via `idf.py build flash monitor`, power on a LUXROBO Battery + Network + Motor block, and hold the ESP32-S3 within 10 cm to verify BLE Tap-to-Pair (`RSSI > -45 dBm`).
