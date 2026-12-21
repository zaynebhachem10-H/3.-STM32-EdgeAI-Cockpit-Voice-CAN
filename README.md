# Edge AI In-Cabin Voice Assistant with CAN Bus Integration on STM32

![Platform](https://shields.io)
![RTOS](https://shields.io)
![AI](https://shields.io)
![Bus](https://shields.io)

An autonomous, offline **Software-Defined Vehicle (SDV)** cockpit voice-command prototype built on the **STM32F407VGT6** (ARM Cortex-M4F @ 168 MHz). The system processes live acoustic signals locally via Edge AI, transmits validated commands over an automotive **CAN Bus** (simulated in hardware Loopback mode), and actuates vehicle body functions without any cloud dependency.

---

##  Key Features & Objectives
* **100% Offline Edge AI Inference:** Zero cloud latency, full driver data privacy, and deterministic offline operation using a quantized INT8 1D-CNN model (`~12.9 KB RAM`, `~46.1 KB Flash`, `4 ms` inference latency).
* **Real-Time Audio Pipeline:** Non-blocking I2S2 Circular DMA acquisition from the onboard digital MEMS microphone (**MP45DT02**), hardware CRC-assisted **PDM-to-PCM** decimation (16 kHz), DC offset removal, and energy-based Voice Activity Detection (VAD).
* **Deterministic FreeRTOS Architecture:** Task synchronization via binary semaphores (`osSemaphoreAcquire` / `osSemaphoreRelease`) isolating audio capture, neural network inference, and vehicle network communication.
* **Automotive CAN 2.0A Integration:** Standard CAN frames (`500 kbit/s`) transmitted from the Voice HMI ECU and received by a simulated **Body Control Module (BCM)** in hardware Loopback mode.
* **Zero-External-Hardware Telemetry:** Live execution logs, confidence scores, and CAN frame traces streamed over ST-LINK **Serial Wire Viewer (SWV / ITM Port 0)**.

---

## System Architecture

```text
[MP45DT02 MEMS Mic] ──(PDM via I2S2 + DMA)──> [PDM2PCM Filter (16 kHz)]
                                                        │
                                            (FreeRTOS Binary Semaphore)
                                                        ▼
[BCM RX Loopback] <──(CAN1 500 kbps)── [Edge Impulse INT8 1D-CNN Classifier]
        │                                               │
        ▼                                    (Confidence >= 75% & VAD)
[Onboard Vehicle LEDs]                       [SWV ITM Console Telemetry]
```

---

## Automotive CAN Frame Matrix

| Voice Command | Target Vehicle Function | CAN ID (Std) | DLC | Payload `[Byte 0, Byte 1]` | Board Actuation (LED) |
| :--- | :--- | :---: | :---: | :--- | :--- |
| **`"Emergency"`** | High-Priority Hazard / SOS Alert | `0x100` | `2` | `[0xFF, Confidence_%]` | 🔴 Red LED (`PD14`) |
| **`"Lights"`** | Headlights Control | `0x320` | `2` | `[0x01, Confidence_%]` | 🟢 Green LED (`PD12`) |
| **`"Wipers"`** | Windshield Wipers Control | `0x320` | `2` | `[0x02, Confidence_%]` | 🟠 Orange LED (`PD13`) |
| *Silence / Noise* | Idle / Monitoring Heartbeat | — | — | — | 🔵 Blue LED (`PD15` Blink) |

---

## 🛠️ Tech Stack & Tools
* **Microcontroller:** STM32F407VGT6 (`STM32F407G-DISC1` Discovery Kit)
* **IDE & Configurator:** STM32CubeIDE, STM32CubeMX, STM32 HAL Drivers
* **RTOS:** FreeRTOS (CMSIS-RTOS v2)
* **TinyML & DSP:** Edge Impulse Studio (MFCC Feature Extraction + Quantized INT8 Keras 1D-CNN), CMSIS-DSP, ST `PDM2PCM`
* **Debugging & Profiling:** ST-LINK/V2-A SWV ITM Data Console & Live Expressions

---

## Repository Structure
* `Core/Src/main.c` — FreeRTOS task orchestration, audio DMA callbacks, VAD preprocessing, CAN TX/RX Loopback logic, and SWV `printf` redirection.
* `Core/Src/ei_wrapper.cpp` & `Core/Inc/ei_wrapper.h` — C/C++ bridge interfacing the C FreeRTOS tasks with the Edge Impulse C++ inference SDK.
* `EdgeImpulse/` — Exported quantized neural network weights (`tflite-model`), MFCC DSP parameters (`model-parameters`), and `edge-impulse-sdk`.
* `onboardMicrophone.ioc` — Complete STM32CubeMX hardware pinout, clock tree (168 MHz), I2S2, DMA, CRC, CAN1, and FreeRTOS configuration.
