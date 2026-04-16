#pragma once

#define TARGET_BOARD_IDENTIFIER "ST41"

#define USBD_PRODUCT_STRING  "STM32F411CE"

#define LED0                    PC13

#define BEEPER                  PB1
#define BEEPER_INVERTED

// ===================== SPI2 — IMU + Baro =====================
#define USE_SPI
#define USE_SPI_DEVICE_2
#define SPI2_SCK_PIN            PB13
#define SPI2_MISO_PIN           PB14
#define SPI2_MOSI_PIN           PB15

// ===================== IMU (MPU9250 primary) =====================
#define USE_IMU_MPU9250
#define MPU9250_SPI_BUS         BUS_SPI2
#define MPU9250_CS_PIN          PB12
#define IMU_MPU9250_ALIGN       CW0_DEG

// Also allow fallback IMUs on same CS pin
#define USE_IMU_MPU6500
#define MPU6500_SPI_BUS         BUS_SPI2
#define MPU6500_CS_PIN          PB12
#define IMU_MPU6500_ALIGN       CW0_DEG

#define USE_IMU_BMI160
#define BMI160_SPI_BUS          BUS_SPI2
#define BMI160_CS_PIN           PB12
#define IMU_BMI160_ALIGN        CW0_DEG

// ===================== Barometer (BMP280 on SPI2) =====================
#define USE_BARO
#define USE_BARO_BMP280
#define USE_BARO_SPI_BMP280
#define BMP280_SPI_BUS          BUS_SPI2
#define BMP280_CS_PIN           PC15

// NOTE: MAX7456 OSD and SPI Flash REMOVED — they hang boot in INAV 9 if not physically present.
// If you have a MAX7456 OSD chip on PC14, uncomment these:
// #define USE_MAX7456
// #define MAX7456_SPI_BUS         BUS_SPI2
// #define MAX7456_CS_PIN          PC14

// ===================== Serial Ports =====================
#define USE_VCP

#define USE_UART1
#define UART1_TX_PIN            PA15
#define UART1_RX_PIN            PB3

#define USE_UART2
#define UART2_TX_PIN            PA2
#define UART2_RX_PIN            PA3

#define USE_SOFTSERIAL1
#define SOFTSERIAL_1_TX_PIN     PA9
#define SOFTSERIAL_1_RX_PIN     PA10

#define USE_SOFTSERIAL2
#define SOFTSERIAL_2_TX_PIN     PA0
#define SOFTSERIAL_2_RX_PIN     PA1
#define SERIAL_PORT_COUNT       5

#define DEFAULT_RX_TYPE         RX_TYPE_SERIAL
#define SERIALRX_PROVIDER       SERIALRX_SBUS
#define SERIALRX_UART           SERIAL_PORT_USART2

// ===================== I2C1 — Compass / Rangefinder =====================
#define USE_I2C
#define USE_I2C_DEVICE_1
#define I2C1_SCL                PB8
#define I2C1_SDA                PB9
#define DEFAULT_I2C_BUS         BUS_I2C1

// Also allow I2C barometers as fallback
#define BARO_I2C_BUS            BUS_I2C1
#define USE_BARO_MS5611
#define USE_BARO_DPS310
#define USE_BARO_SPL06

// Compass
#define USE_MAG
#define MAG_I2C_BUS             BUS_I2C1
#define USE_MAG_MPU9250
#define USE_MAG_HMC5883
#define USE_MAG_QMC5883
#define USE_MAG_IST8310
#define USE_MAG_MAG3110
#define USE_MAG_LIS3MDL
#define MAG_HMC5883_ALIGN       CW0_DEG

// ===================== ADC =====================
#define USE_ADC
#define ADC_INSTANCE                ADC1
#define ADC1_DMA_STREAM             DMA2_Stream0
#define ADC_CHANNEL_1_PIN           PB0
#define ADC_CHANNEL_2_PIN           PA6
#define ADC_CHANNEL_3_PIN           PA7
#define VBAT_ADC_CHANNEL            ADC_CHN_1
#define RSSI_ADC_CHANNEL            ADC_CHN_2
#define AIRSPEED_ADC_CHANNEL        ADC_CHN_3

// ===================== LED Strip =====================
#define USE_LED_STRIP
#define WS2811_PIN                  PA8

// ===================== Output / Protocol =====================
#define USE_DSHOT
#define USE_ESC_SENSOR
#define USE_SERIAL_4WAY_BLHELI_INTERFACE

// NOTE: FEATURE_OSD removed — requires MAX7456 chip. Re-add if you have one.
#define DEFAULT_FEATURES        (FEATURE_TX_PROF_SEL | FEATURE_VBAT | FEATURE_TELEMETRY | FEATURE_SOFTSERIAL)

#define TARGET_IO_PORTA         0xffff
#define TARGET_IO_PORTB         0xffff
#define TARGET_IO_PORTC         0xffff
#define TARGET_IO_PORTD         (BIT(2))

#define MAX_PWM_OUTPUT_PORTS       11
