#pragma once
#include <cmath>

// Pure helper functions so they can be unit tested on the PC (env:native).

// Returns true if a reading is inside the sensor's valid range.
// DHT22 specs: temperature -40 to 80 C, humidity 0 to 100 %.
inline bool isValidReading(float tempC, float humidity) {
  if (std::isnan(tempC) || std::isnan(humidity)) return false;
  if (tempC < -40.0f || tempC > 80.0f) return false;
  if (humidity < 0.0f || humidity > 100.0f) return false;
  return true;
}

// Converts Celsius to Fahrenheit.
inline float celsiusToFahrenheit(float tempC) {
  return tempC * 9.0f / 5.0f + 32.0f;
}
