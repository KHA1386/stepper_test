#include <unity.h>
#include "stepper_math.h"
using namespace stepper_math;

void setUp() {}
void tearDown() {}

void test_steps_per_rev() {
  TEST_ASSERT_EQUAL_UINT32(200, stepsPerRev(1));
  TEST_ASSERT_EQUAL_UINT32(3200, stepsPerRev(16));
  TEST_ASSERT_EQUAL_UINT32(51200, stepsPerRev(256));
}

void test_invalid_microsteps() {
  TEST_ASSERT_EQUAL_UINT32(0, stepsPerRev(0));
  TEST_ASSERT_EQUAL_UINT32(0, stepsPerRev(3));
  TEST_ASSERT_EQUAL_UINT32(0, stepsPerRev(512));
}

void test_rpm_to_half_period() {
  // 18.75 vòng/phút x 3200 bước/vòng = 1000 bước/s -> nửa chu kỳ 500 us
  TEST_ASSERT_EQUAL_UINT32(500, rpmToHalfPeriodUs(18.75f, 16));
}

void test_rpm_edge_cases() {
  TEST_ASSERT_EQUAL_UINT32(0, rpmToHalfPeriodUs(0.0f, 16));
  TEST_ASSERT_EQUAL_UINT32(0, rpmToHalfPeriodUs(-5.0f, 16));
  TEST_ASSERT_EQUAL_UINT32(0, rpmToHalfPeriodUs(10.0f, 3));      // ms sai
  TEST_ASSERT_EQUAL_UINT32(0, rpmToHalfPeriodUs(10000.0f, 16));  // quá nhanh
}

void test_degrees_to_steps() {
  TEST_ASSERT_EQUAL_UINT32(3200, degreesToSteps(360.0f, 16));
  TEST_ASSERT_EQUAL_UINT32(800, degreesToSteps(90.0f, 16));
  TEST_ASSERT_EQUAL_UINT32(1, degreesToSteps(1.8f, 1));
  TEST_ASSERT_EQUAL_UINT32(800, degreesToSteps(-90.0f, 16));  // dùng độ lớn, hướng do DIR
}

void test_current_safe() {
  TEST_ASSERT_TRUE(isCurrentSafe(800, 1300));
  TEST_ASSERT_TRUE(isCurrentSafe(1300, 1300));
  TEST_ASSERT_FALSE(isCurrentSafe(1500, 1300));
  TEST_ASSERT_FALSE(isCurrentSafe(0, 1300));
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_steps_per_rev);
  RUN_TEST(test_invalid_microsteps);
  RUN_TEST(test_rpm_to_half_period);
  RUN_TEST(test_rpm_edge_cases);
  RUN_TEST(test_degrees_to_steps);
  RUN_TEST(test_current_safe);
  return UNITY_END();
}