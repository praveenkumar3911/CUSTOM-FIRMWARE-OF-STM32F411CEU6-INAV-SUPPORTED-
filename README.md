# Custom INAV Firmware for STM32F411CEU6 (BlackPill)

> Custom flight controller firmware target for INAV 6.0 running on a **WeAct STM32F411CEU6 (BlackPill)** board.

---

## 📦 Hardware Components

| Component | Interface | Notes |
|-----------|-----------|-------|
| STM32F411CEU6 (BlackPill) | — | Flight Controller MCU |
| MPU9250 | SPI2 | Primary IMU (Gyro + Accel + Mag) |
| BMP280 | SPI2 | Barometer (altitude) |
| Compass (HMC5883/QMC5883/IST8310/LIS3MDL) | I2C1 | External magnetometer |
| GPS Module | UART1 | Navigation |
| RC Receiver (SBUS) | UART2 | Radio control input |
| ESC ×4–6 | PWM / DSHOT | Motor outputs |
| WS2811 LED Strip | PA8 | Addressable LEDs |
| Buzzer | PB1 | Audio alerts (active LOW) |
| USB (VCP) | USB FS | INAV Configurator connection |

---

## 🔌 Pin Mapping

### SPI2 — IMU & Barometer
| Pin | Function |
|-----|----------|
| PB13 | SPI2 SCK |
| PB14 | SPI2 MISO |
| PB15 | SPI2 MOSI |
| PB12 | MPU9250 CS |
| PC15 | BMP280 CS |

### I2C1 — Compass & Rangefinder
| Pin | Function |
|-----|----------|
| PB8 | I2C1 SCL |
| PB9 | I2C1 SDA |

### UART1 — GPS
| Pin | Function |
|-----|----------|
| PA15 | TX (FC → GPS) |
| PB3  | RX (GPS → FC) |

### UART2 — RC Receiver (SBUS)
| Pin | Function |
|-----|----------|
| PA2 | TX |
| PA3 | RX (SBUS in) |

### Motor Outputs (DSHOT/PWM)
| Motor | Pin |
|-------|-----|
| Motor 1 | PB4 |
| Motor 2 | PB5 |
| Motor 3 | PB6 |
| Motor 4 | PB7 |
| Motor 5 | PA5 |
| Motor 6 | PB10 |

### ADC
| Function | Pin |
|----------|-----|
| Battery Voltage (VBAT) | PB0 |
| RSSI | PA6 |
| Airspeed | PA7 |

### Misc
| Function | Pin |
|----------|-----|
| Status LED | PC13 |
| Buzzer | PB1 (Active LOW) |
| WS2811 LED Strip | PA8 |

---

## 📁 Repository Structure

```
├── target/
│   ├── CUSTOM_F411/
│   │   ├── target.h       ← Pin definitions & peripheral config
│   │   ├── target.c       ← Timer/PWM hardware mapping
│   │   └── CMakeLists.txt
│   └── STM32F411CE/
│       ├── target.h
│       ├── target.c
│       └── CMakeLists.txt
├── INAV_6.0_BlackPill_STM32F411CE_FLASH.hex  ← Pre-built firmware binary
├── build.sh               ← Build script
└── README.md
```

---

## 🚀 How to Flash

1. Download `INAV_6.0_BlackPill_STM32F411CE_FLASH.hex`
2. Open **INAV Configurator**
3. Go to **Firmware Flasher**
4. Click "Load Firmware (Local)" and select the `.hex` file
5. Click **Flash Firmware**

Or use STM32CubeProgrammer:
```bash
STM32_Programmer_CLI -c port=USB1 -d INAV_6.0_BlackPill_STM32F411CE_FLASH.hex -v -rst
```

---

## 🔧 Building from Source

Place the `CUSTOM_F411` folder inside the INAV source tree:
```
inav/src/main/target/CUSTOM_F411/
```

Then build:
```bash
make TARGET=CUSTOM_F411
```
Or use the included `build.sh` script.

---

## ⚠️ Notes

- MAX7456 OSD is **disabled** by default (not physically present). Uncomment in `target.h` if you have one.
- DSHOT protocol is enabled. Configure ESC protocol in INAV Configurator → Outputs.
- Buzzer is **active LOW** — connect `(+)` to 5V, `(-)` to **PB1**.

---

## 📜 License

Based on [INAV Flight](https://github.com/iNavFlight/inav) — licensed under GPL v3.
