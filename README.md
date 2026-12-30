# ⚡ ESP32 16-Channel Relay Sequencer & Light Show

An embedded systems project that drives a **16-Channel 5V Low-Level Trigger Relay Module** using an **ESP32-WROOM-32 DevKit** to execute 7 dynamic switching patterns. Designed with full optical isolation using **PC817 optocouplers** and **Toshiba ULN2803APG** Darlington transistor arrays, this setup is ideal for high-voltage lighting displays, festive light shows, industrial automation testing, and multi-channel load sequencing.

---

## 📸 Project Preview

| Active Sequencer View | Full Bench Setup |
| :---: | :---: |
| ![Active Relay View](ESP32_16_Channel_Relay_sequencer_view1.jpeg) | ![Full Bench Setup](ESP32_16_Channel_Relay_sequencer_view2.jpeg) |

| ESP32 DevKit Wiring | Close-Up of Relay Module & Drivers |
| :---: | :---: |
| ![ESP32 Wiring](ESP32_16_Channel_Relay_sequencer_view3.jpeg) | ![Relay Module Close-Up](ESP32_16_Channel_Relay_sequencer_view4.jpeg) |

---



https://github.com/user-attachments/assets/93adef45-c6fc-42a0-9049-ebf8200c30f3




## ✨ Features

* **16 Independent Channels:** Controls up to 16 separate AC or DC loads simultaneously.
* **7 Built-in Light Show Patterns:** Includes blinking, sequential cascades, running/reverse chases, alternate odd/even grouping, and a symmetrical center-out expansion.
* **Active-LOW (Low-Level Trigger) Logic:** Relays energize on `LOW` (`0V`) and de-energize on `HIGH` (`3.3V`), with startup initialization preventing accidental chatter or glitches on boot.
* **Hardware Protection & Isolation:** Built around **16× PC817 optocouplers** to isolate the ESP32 from inductive kickback and **2× Toshiba ULN2803APG** 8-channel Darlington driver ICs to sink the coil currents reliably.
* **Customizable Timing:** Easily tweak `blinkDelay`, `sequenceDelay`, and `chaseDelay` directly in the sketch to adjust animation speeds.

---

## 🛠️ Hardware Components

* **Microcontroller:** ESP32-WROOM-32 DevKit (30-pin)
* **Relay Board:** 16-Channel 5V Low-Level Trigger Relay Module
  * **Relays:** 16× Songle SRD-05VDC-SL-C (Rated: 10A 250VAC / 10A 30VDC)
  * **Driver ICs:** 2× Toshiba ULN2803APG (8-Channel Darlington Sink Drivers)
  * **Isolation:** 16× PC817 Optocouplers
* **Power Supply:** Dedicated 5V DC supply (minimum 2A recommended, e.g., power bank or 5V SMPS) for the relay coils.
* **Wiring & Prototyping:** Breadboard and jumper wires.

---

## 🔌 Circuit Connections & Pinout

### ESP32 to 16-Channel Relay Module
All 16 relay input pins (`IN1`–`IN16`) are mapped directly to safe GPIO pins on the ESP32:

| Relay Channel | ESP32 GPIO | Relay Channel | ESP32 GPIO |
| :---: | :---: | :---: | :---: |
| **IN1** (Relay 1) | `GPIO 4` | **IN9** (Relay 9) | `GPIO 22` |
| **IN2** (Relay 2) | `GPIO 13` | **IN10** (Relay 10) | `GPIO 23` |
| **IN3** (Relay 3) | `GPIO 14` | **IN11** (Relay 11) | `GPIO 25` |
| **IN4** (Relay 4) | `GPIO 16` | **IN12** (Relay 12) | `GPIO 26` |
| **IN5** (Relay 5) | `GPIO 17` | **IN13** (Relay 13) | `GPIO 27` |
| **IN6** (Relay 6) | `GPIO 18` | **IN14** (Relay 14) | `GPIO 32` |
| **IN7** (Relay 7) | `GPIO 19` | **IN15** (Relay 15) | `GPIO 33` |
| **IN8** (Relay 8) | `GPIO 21` | **IN16** (Relay 16) | `GPIO 2` |

### Power Supply Connections
* **5V External Supply (`+`)** → Relay Module `5V` screw terminal / pin
* **5V External Supply (`-`)** → Relay Module `GND` screw terminal / pin
* **Common Ground:** Connect **ESP32 `GND`** to the **Relay Module `GND`** so both boards share a common logic reference.

> **⚠️ Power Note:** When all 16 relays are energized at the same time (e.g., during the `allBlink()` pattern), the coils draw roughly **~1.1A–1.3A at 5V**. Always power the relay module from an external 5V source rather than the ESP32's onboard voltage regulator.

---

## ⚙️ How It Works

1. **Boot-Up Safety:** In `setup()`, every pin is written `HIGH` *before* setting `pinMode(OUTPUT)` so that all active-low relays stay safely `OFF` during initialization.
2. **Optical Isolation & Amplification:** When an ESP32 pin goes `LOW`, current flows through the internal LED of the corresponding **PC817 optocoupler** and turns on the onboard red indicator LED. The optocoupler triggers the **Toshiba ULN2803APG** Darlington array, which safely sinks current from the 5V Songle relay coil to ground, mechanically closing the relay contacts.
3. **Pattern Sequencing:** The `loop()` function continuously cycles through 7 programmed animations:
   1. **All Blink:** Flashes all 16 relays ON and OFF simultaneously 3 times.
   2. **Sequential Off:** Turns all 16 relays ON, then switches them OFF one by one from Relay 1 to 16.
   3. **Sequential On:** Starts with all OFF, then latches them ON one by one from Relay 1 to 16.
   4. **Running Chase:** Fires one relay at a time moving forward (1 → 16).
   5. **Reverse Chase:** Fires one relay at a time moving backward (16 → 1).
   6. **Alternate Groups:** Toggles all even-numbered indices against all odd-numbered indices.
   7. **Center Out:** Expands symmetrically outward starting from the middle relays (8 & 9) out to the edges (1 & 16).

---

