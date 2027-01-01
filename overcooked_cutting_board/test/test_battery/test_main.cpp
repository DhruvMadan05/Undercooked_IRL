#include <unity.h>

#include <BatteryLevel.h>

void setUp() {}
void tearDown() {}

void test_percent_at_the_ends_and_between() {
  TEST_ASSERT_EQUAL_UINT8(0, battery::percent(0));
  TEST_ASSERT_EQUAL_UINT8(0, battery::percent(3300));
  TEST_ASSERT_EQUAL_UINT8(50, battery::percent(3840));
  TEST_ASSERT_EQUAL_UINT8(75, battery::percent(3985));
  TEST_ASSERT_EQUAL_UINT8(100, battery::percent(4180));
  TEST_ASSERT_EQUAL_UINT8(100, battery::percent(4300));
}

void test_percent_never_falls_as_voltage_rises() {
  uint8_t last = 0;
  for (uint16_t mv = 3000; mv <= 4300; mv++) {
    uint8_t p = battery::percent(mv);
    TEST_ASSERT_TRUE(p >= last);
    last = p;
  }
}

void test_pixels() {
  TEST_ASSERT_EQUAL_UINT8(1, battery::pixels(0, 5));
  TEST_ASSERT_EQUAL_UINT8(1, battery::pixels(20, 5));
  TEST_ASSERT_EQUAL_UINT8(2, battery::pixels(21, 5));
  TEST_ASSERT_EQUAL_UINT8(5, battery::pixels(81, 5));
  TEST_ASSERT_EQUAL_UINT8(5, battery::pixels(100, 5));
}

void test_low_warning_holds_until_clearly_recharged() {
  TEST_ASSERT_FALSE(battery::low(16, false));
  TEST_ASSERT_TRUE(battery::low(15, false));
  TEST_ASSERT_TRUE(battery::low(20, true));
  TEST_ASSERT_FALSE(battery::low(21, true));
}

void test_no_battery() {
  TEST_ASSERT_FALSE(battery::fitted(0));
  TEST_ASSERT_TRUE(battery::fitted(3300));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_percent_at_the_ends_and_between);
  RUN_TEST(test_percent_never_falls_as_voltage_rises);
  RUN_TEST(test_pixels);
  RUN_TEST(test_low_warning_holds_until_clearly_recharged);
  RUN_TEST(test_no_battery);
  return UNITY_END();
}
