# DH22 test (ESP32 + DHT22)

PlatformIO project for reading a DHT22 temperature/humidity sensor on an ESP32.

## Wiring
| DHT22 pin | ESP32 |
|-----------|-------|
| VCC (+)   | 3V3   |
| DATA      | GPIO 4 (change `DHT_PIN` in `platformio.ini`) |
| GND (-)   | GND   |

Add a 10 kΩ pull-up resistor between DATA and VCC if your module doesn't have one.

## Usage (VS Code + PlatformIO extension)
- Build: `PlatformIO: Build`
- Upload to board: `PlatformIO: Upload`
- View readings: `PlatformIO: Serial Monitor` (115200 baud)
- Unit tests (run on PC): `PlatformIO: Test` with env `native`

## Layout
- `src/main.cpp` - firmware: reads the sensor and prints to serial every 2 s
- `src/sensor_logic.h` - pure helper functions (validation, unit conversion)
- `test/test_sensor_logic/` - Unity unit tests for the helpers
