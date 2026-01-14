# Smart Temperature and Humidity Monitoring System

A microcontroller-based environmental monitoring system that continuously measures **temperature** and **humidity**, displays real-time data on an **I2C LCD**, and triggers **audio/visual alerts** when temperature exceeds a defined safety threshold.

---

## Project Overview

Maintaining optimal environmental conditions is critical in applications such as **server rooms**, **laboratories**, **storage facilities**, and **greenhouses**.  
This project provides a **low-cost**, **reliable**, and **real-time monitoring solution** using an **Arduino Uno** and a **DHT11 sensor**.

The system actively alerts users when overheating occurs, eliminating the need for manual checks and reducing response time to critical conditions.

---

## Features

- Real-time temperature (°C) and humidity (%) monitoring  
- 16x2 I2C LCD live display  
- Audio alert using an active piezo buzzer  
- Visual status indicators (Red & Green LEDs)  
- Configurable temperature threshold  
- Serial output for debugging and data logging  
- Simple, modular, and extensible design  

---

## Hardware Components

| Component | Specification |
|---------|---------------|
| Microcontroller | Arduino Uno R3 |
| Sensor | DHT11 Temperature & Humidity Sensor |
| Display | 16x2 LCD with I2C Backpack |
| Buzzer | 5V Active Piezo Buzzer |
| LEDs | Red & Green (5mm) |
| Resistors | 220Ω (LEDs), 10kΩ (Pull-up) |
| Power | USB 5V |

---

## Pin Configuration

| Component | Arduino Pin |
|---------|-------------|
| DHT11 Data | D2 |
| Red LED | D8 |
| Green LED | D9 |
| Buzzer | D10 |
| LCD I2C | SDA → A4, SCL → A5 |

**LCD I2C address:** `0x27`

---

## Software Requirements

- Arduino IDE (v2.3.2 or later)
- Libraries:
  - DHT sensor library by Adafruit
  - LiquidCrystal_I2C

Install libraries via:  
`Arduino IDE → Tools → Manage Libraries`

---

## System Logic

1. Read temperature and humidity every **2 seconds**
2. Display values on the LCD
3. Compare temperature against **30°C threshold**
4. If temperature > 30°C:
   - Red LED ON
   - Green LED OFF
   - Buzzer sounds
5. Otherwise:
   - Green LED ON
   - Red LED OFF
   - Buzzer silent

---

## Testing Summary

| Test Case | Result |
|---------|--------|
| Power On | Passed |
| Normal Temperature | Passed |
| Overheating (>30°C) | Passed |
| Sensor Disconnection | Passed |

---

## Results

- Temperature accuracy: ±2°C (within DHT11 specifications)
- Alert latency: < 2 seconds
- Stable operation under continuous use

---

## Known Limitations

- DHT11 has limited accuracy compared to DHT22 or BME280
- No wireless connectivity
- USB-powered only
- Indoor use only

---

## Future Improvements

- Replace Arduino Uno with ESP32 for IoT connectivity
- Cloud dashboards (Blynk / ThingSpeak)
- SD card data logging
- Mobile app monitoring
- Relay-based automatic fan or AC control

---


## License

This project is released for **educational and academic use**.  
You are free to modify and extend it with proper attribution.

---

## Contact

For questions, improvements, or educational use, feel free to open an **Issue** or submit a **Pull Request**.

