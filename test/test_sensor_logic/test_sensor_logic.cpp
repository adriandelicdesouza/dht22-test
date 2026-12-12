#include <unity.h>
#include <cmath>
#include "sensor_logic.h"

void setUp() {}
void tearDown() {}

void test_valid_reading_accepted() {
  TEST_ASSERT_TRUE(isValidReading(22.5f, 45.0f));
}

void test_nan_rejected() {
  TEST_ASSERT_FALSE(isValidReading(NAN, 45.0f));
  TEST_ASSERT_FALSE(isValidReading(22.5f, NAN));
}

void test_temperature_range_limits() {
  TEST_ASSERT_TRUE(isValidReading(-40.0f, 50.0f));
  TEST_ASSERT_TRUE(isValidReading(80.0f, 50.0f));
  TEST_ASSERT_FALSE(isValidReading(-40.1f, 50.0f));
  TEST_ASSERT_FALSE(isValidReading(80.1f, 50.0f));
}

void test_humidity_range_limits() {
  TEST_ASSERT_TRUE(isValidReading(20.0f, 0.0f));
  TEST_ASSERT_TRUE(isValidReading(20.0f, 100.0f));
  TEST_ASSERT_FALSE(isValidReading(20.0f, -0.1f));
  TEST_ASSERT_FALSE(isValidReading(20.0f, 100.1f));
}

void test_celsius_to_fahrenheit() {
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 32.0f, celsiusToFahrenheit(0.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, 212.0f, celsiusToFahrenheit(100.0f));
  TEST_ASSERT_FLOAT_WITHIN(0.01f, -40.0f, celsiusToFahrenheit(-40.0f));
}

int main(int, char**) {
  UNITY_BEGIN();
  RUN_TEST(test_valid_reading_accepted);
  RUN_TEST(test_nan_rejected);
  RUN_TEST(test_temperature_range_limits);
  RUN_TEST(test_humidity_range_limits);
  RUN_TEST(test_celsius_to_fahrenheit);
  return UNITY_END();
}
