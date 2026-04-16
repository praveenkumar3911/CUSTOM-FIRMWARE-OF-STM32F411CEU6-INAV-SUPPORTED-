# 🛠️ Custom STM32F411CEU6 Flight Controller — Wiring Diagram & Pin Map

> Based on `CUSTOM_F411/target.h` and `CUSTOM_F411/target.c`

---

## 📊 Component Summary

| # | Component | Interface | Notes |
|---|-----------|-----------|-------|
| 1 | **MPU9250** (Primary IMU) | SPI2 | Gyro + Accel + Mag (internal) |
| 2 | **MPU6500 / BMI160** (Fallback IMU) | SPI2 | Same CS pin as MPU9250 |
| 3 | **BMP280** (Barometer) | SPI2 | Separate CS pin |
| 4 | **Magnetometer** (HMC5883/QMC5883/IST8310/LIS3MDL) | I2C1 | External compass |
| 5 | **GPS Module** | UART1 | TX=PA15, RX=PB3 |
| 6 | **RC Receiver (SBUS)** | UART2 | TX=PA2, RX=PA3 |
| 7 | **Motors 1–4 (ESC)** | PWM/DSHOT | PB4, PB5, PB6, PB7 |
| 8 | **Motors 5–6 (ESC)** | PWM/DSHOT | PA5, PB10 |
| 9 | **Beeper / Buzzer** | TIM3 CH4 | PB1 (inverted) |
| 10 | **LED Strip (WS2811)** | TIM1 CH1 | PA8 |
| 11 | **Voltage Monitor (VBat)** | ADC1 CH1 | PB0 |
| 12 | **RSSI Monitor** | ADC1 CH2 | PA6 |
| 13 | **Airspeed Sensor** | ADC1 CH3 | PA7 |
| 14 | **Status LED (onboard)** | GPIO | PC13 |
| 15 | **USB (VCP)** | USB FS | Built-in |

---

## 🔌 Full Pin Mapping Table

### SPI2 Bus — IMU + Barometer

| Signal | STM32 Pin | Component |
|--------|-----------|-----------|
| SPI2_SCK | **PB13** | MPU9250, BMP280 (shared clock) |
| SPI2_MISO | **PB14** | MPU9250, BMP280 (shared data in) |
| SPI2_MOSI | **PB15** | MPU9250, BMP280 (shared data out) |
| CS (IMU) | **PB12** | MPU9250 / MPU6500 / BMI160 chip select |
| CS (Baro) | **PC15** | BMP280 chip select |

### I2C1 Bus — Compass & Rangefinder

| Signal | STM32 Pin | Component |
|--------|-----------|-----------|
| I2C1_SCL | **PB8** | Magnetometer, Rangefinder (VL53L1X) |
| I2C1_SDA | **PB9** | Magnetometer, Rangefinder (VL53L1X) |

> All I2C devices share PB8/PB9. The bus address differentiates them.

### UART1 — GPS

| Signal | STM32 Pin | Direction |
|--------|-----------|-----------|
| UART1_TX | **PA15** | FC → GPS |
| UART1_RX | **PB3** | GPS → FC |

### UART2 — RC Receiver (SBUS)

| Signal | STM32 Pin | Direction |
|--------|-----------|-----------|
| UART2_TX | **PA2** | FC → RX (optional telemetry) |
| UART2_RX | **PA3** | RX → FC (SBUS signal in) |

### Motor Outputs (ESC) — PWM / DSHOT

| Motor | Timer | Channel | STM32 Pin |
|-------|-------|---------|-----------|
| Motor 1 | TIM3 | CH1 | **PB4** |
| Motor 2 | TIM3 | CH2 | **PB5** |
| Motor 3 | TIM4 | CH1 | **PB6** |
| Motor 4 | TIM4 | CH2 | **PB7** |
| Motor 5 | TIM2 | CH1 | **PA5** |
| Motor 6 | TIM2 | CH3 | **PB10** |

### ADC — Analog Monitoring

| Function | STM32 Pin | ADC Channel |
|----------|-----------|-------------|
| VBAT (Battery Voltage) | **PB0** | ADC1 CH1 |
| RSSI | **PA6** | ADC1 CH2 |
| Airspeed | **PA7** | ADC1 CH3 |

### Miscellaneous

| Function | STM32 Pin | Timer | Notes |
|----------|-----------|-------|-------|
| Status LED | **PC13** | — | Active LOW (built-in BlackPill LED) |
| Beeper | **PB1** | TIM3 CH4 | `BEEPER_INVERTED` — Active LOW |
| LED Strip (WS2811) | **PA8** | TIM1 CH1 | NeoPixel-compatible |
| PPM Input | **PA3** | TIM5 CH4 | Shares pin with UART2_RX |
| SoftSerial1 TX | **PA9** | — | Optional serial port |
| SoftSerial1 RX | **PA10** | — | Optional serial port |
| SoftSerial2 TX | **PA0** | — | Optional serial port |
| SoftSerial2 RX | **PA1** | — | Optional serial port |

---

## 🗺️ Wiring Diagram (Block)

```mermaid
graph TD
    MCU["STM32F411CEU6 (BlackPill)"]

    subgraph SPI2["SPI2 Bus (PB13/PB14/PB15)"]
        MPU9250["MPU9250 IMU\nCS → PB12"]
        BMP280["BMP280 Baro\nCS → PC15"]
    end

    subgraph I2C1["I2C1 Bus (PB8 SCL / PB9 SDA)"]
        MAG["Compass\n(HMC5883/QMC5883/IST8310)"]
        VL53["VL53L1X Rangefinder"]
    end

    subgraph UART1["UART1 (PA15 TX / PB3 RX)"]
        GPS["GPS Module"]
    end

    subgraph UART2["UART2 (PA2 TX / PA3 RX)"]
        SBUS["RC Receiver\n(SBUS)"]
    end

    subgraph MOTORS["Motor Outputs (DSHOT/PWM)"]
        M1["Motor 1 → PB4"]
        M2["Motor 2 → PB5"]
        M3["Motor 3 → PB6"]
        M4["Motor 4 → PB7"]
        M5["Motor 5 → PA5"]
        M6["Motor 6 → PB10"]
    end

    subgraph ADC["ADC1 Inputs"]
        VBAT["VBat → PB0"]
        RSSI["RSSI → PA6"]
        AIRSPD["Airspeed → PA7"]
    end

    BEEPER["Buzzer → PB1\n(Inverted)"]
    LED["LED Strip WS2811\n→ PA8"]
    ONBOARD_LED["Status LED → PC13"]
    USB["USB VCP"]

    MCU --> SPI2
    MCU --> I2C1
    MCU --> UART1
    MCU --> UART2
    MCU --> MOTORS
    MCU --> ADC
    MCU --> BEEPER
    MCU --> LED
    MCU --> ONBOARD_LED
    MCU --> USB
```

---

## ⚠️ Important Wiring Notes

> [!IMPORTANT]
> **PPM vs UART2**: PA3 is shared between `TIM5_CH4 (PPM input)` and `UART2_RX (SBUS)`. Only one mode can be used at a time. Since the default is SBUS on UART2, **do NOT connect a PPM receiver to PA3** unless you switch RX type.

> [!WARNING]
> **BMP280 CS on PC15**: PC15 on STM32F411 is an **oscillator pin** if an external crystal is used. On a BlackPill using the HSI clock (no external crystal), PC15 is free for GPIO use — verify your board's clock source before using this pin.

> [!NOTE]
> **MAX7456 OSD is REMOVED** from this config intentionally. If you add an OSD chip on PC14, uncomment its definitions in `target.h`.

> [!TIP]
> **DSHOT support is enabled** (`USE_DSHOT`). Motors can run DSHOT300/DSHOT600 protocols. Configure in INAV Configurator → Outputs tab. **ESC telemetry is also enabled** (`USE_ESC_SENSOR`).

---

## 🔌 Quick Physical Wiring Guide

```
BlackPill Pin │ Wire To
──────────────┼──────────────────────────────────────
PB13 (SPI SCK)│ MPU9250 SCL  +  BMP280 SCK
PB14 (SPI MISO│ MPU9250 SDO  +  BMP280 SDO
PB15 (SPI MOSI│ MPU9250 SDA  +  BMP280 SDI
PB12          │ MPU9250 CS (chip select)
PC15          │ BMP280 CS (chip select)
──────────────┼──────────────────────────────────────
PB8 (I2C SCL) │ Compass SCL  +  VL53L1X SCL
PB9 (I2C SDA) │ Compass SDA  +  VL53L1X SDA
──────────────┼──────────────────────────────────────
PA15 (UART1TX)│ GPS RX
PB3  (UART1RX)│ GPS TX
──────────────┼──────────────────────────────────────
PA2  (UART2TX)│ RC Receiver RX (if needed)
PA3  (UART2RX)│ RC Receiver SBUS out
──────────────┼──────────────────────────────────────
PB4           │ ESC 1 Signal
PB5           │ ESC 2 Signal
PB6           │ ESC 3 Signal
PB7           │ ESC 4 Signal
PA5           │ ESC 5 Signal (if used)
PB10          │ ESC 6 Signal (if used)
──────────────┼──────────────────────────────────────
PB0           │ Battery voltage divider output
PA6           │ RSSI signal (0–3.3V)
PA7           │ Airspeed sensor analog out
──────────────┼──────────────────────────────────────
PB1           │ Buzzer (-) terminal  [inverted, active LOW]
PA8           │ WS2811 LED strip data
PC13          │ (Internal LED, no wiring needed)
──────────────┼──────────────────────────────────────
USB Micro-B   │ INAV Configurator / Flashing
```
