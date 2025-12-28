# Air Quality Monitor - BME680, PM2.5, Odour & H2S Sensor Working

## Project Status
✅ **BME PM and Odour and H2S Sensor Working**

Complete environmental air quality monitoring system using ESP32 with multiple sensors.

## Sensors Integrated

### ✅ BME680 (Bosch Environmental Sensor)
- Temperature: ~20°C
- Humidity: ~60%
- Pressure: ~990 hPa
- Air Quality Index (IAQ) via BSEC library
- Status: **WORKING**

### ✅ H2S Gas Sensor
- Hydrogen Sulfide detection
- ADC Channel 6 (GPIO 34)
- Raw value range: 0-4095
- Status: **WORKING**

### ✅ Odour Sensor
- Air odour detection
- ADC Channel 7 (GPIO 35)
- Raw value range: 0-4095
- Status: **WORKING**

### PM2.5 Sensor (DFRobot SEN0460)
- Particulate Matter: PM1.0, PM2.5, PM10
- I2C Address: 0x19
- Status: Integration in progress

## Output Format

JSON stream every 3 seconds:
```json
{
  "temperature": 20.38,
  "humidity": 60.86,
  "pressure": 990.86,
  "iaq": 0.0,
  "h2s": 925,
  "odor": 1109,
  "pm1_0": 0,
  "pm2_5": 0,
  "pm10": 0
}
```

## Hardware

- **MCU**: ESP32
- **Communication**: I2C, ADC
- **I2C Pins**: GPIO 21 (SDA), GPIO 22 (SCL)
- **ADC Pins**: GPIO 34 (H2S), GPIO 35 (Odour)

## Build & Flash

```bash
# Build
idf.py build

# Flash
idf.py -p /dev/ttyUSB0 flash

# Monitor
idf.py -p /dev/ttyUSB0 monitor
```

## Components

- BME680 sensor driver
- BSEC algorithm (Bosch Sensortec Environmental Cluster)
- DFRobot PM2.5 sensor library
- FreeRTOS + ESP-IDF

## Author
arjunc23
