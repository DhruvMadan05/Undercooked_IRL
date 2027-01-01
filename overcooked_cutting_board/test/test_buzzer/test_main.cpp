// The buzzer's note stepping, on the laptop: pio test -e native
#include <BuzzerTune.h>
#include <unity.h>

using station::BuzzerTune;
using station::Note;

void setUp() {}
void tearDown() {}

constexpr Note kTwoBlips[] = {{2000, 100}, {0, 50}, {1000, 100}};

void test_silent_until_played() {
  BuzzerTune tune;
  TEST_ASSERT_FALSE(tune.playing());
  TEST_ASSERT_EQUAL(0, tune.update(1234));
}

void test_steps_through_notes_and_rests() {
  BuzzerTune tune;
  tune.play(kTwoBlips, 1000);
  TEST_ASSERT_EQUAL(2000, tune.update(1000));
  TEST_ASSERT_EQUAL(2000, tune.update(1099));
  TEST_ASSERT_EQUAL(0, tune.update(1100));
  TEST_ASSERT_TRUE(tune.playing()); // a rest is not the end
  TEST_ASSERT_EQUAL(1000, tune.update(1150));
  TEST_ASSERT_EQUAL(0, tune.update(1250));
  TEST_ASSERT_FALSE(tune.playing());
}

void test_slow_loop_skips_notes_instead_of_stretching_them() {
  BuzzerTune tune;
  tune.play(kTwoBlips, 0);
  TEST_ASSERT_EQUAL(1000, tune.update(200));
  tune.play(kTwoBlips, 0);
  TEST_ASSERT_EQUAL(0, tune.update(5000));
  TEST_ASSERT_FALSE(tune.playing());
}

void test_new_tune_replaces_the_old_one() {
  BuzzerTune tune;
  tune.play(kTwoBlips, 0);
  tune.update(120);
  tune.play(kTwoBlips, 120);
  TEST_ASSERT_EQUAL(2000, tune.update(130));
}

void test_clock_wrap() {
  BuzzerTune tune;
  tune.play(kTwoBlips, 0xFFFFFFFFu - 49);
  TEST_ASSERT_EQUAL(2000, tune.update(49)); // 99 ms in
  TEST_ASSERT_EQUAL(0, tune.update(50));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_silent_until_played);
  RUN_TEST(test_steps_through_notes_and_rests);
  RUN_TEST(test_slow_loop_skips_notes_instead_of_stretching_them);
  RUN_TEST(test_new_tune_replaces_the_old_one);
  RUN_TEST(test_clock_wrap);
  return UNITY_END();
}
