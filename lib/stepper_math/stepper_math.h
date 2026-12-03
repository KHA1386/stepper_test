#pragma once
#include <stdint.h>

namespace stepper_math {

constexpr uint16_t FULL_STEPS_PER_REV = 200;  // 1.8 độ/bước
constexpr uint32_t MIN_HALF_PERIOD_US = 5;    // giới hạn an toàn cho vòng lặp delayMicroseconds

bool     isValidMicrosteps(uint16_t ms);                  // 1,2,4,...,256
uint32_t stepsPerRev(uint16_t ms);                        // 0 nếu ms không hợp lệ
uint32_t rpmToHalfPeriodUs(float rpm, uint16_t ms);       // 0 nếu không hợp lệ hoặc quá nhanh
uint32_t degreesToSteps(float deg, uint16_t ms);          // làm tròn, 0 nếu ms không hợp lệ
bool     isCurrentSafe(uint16_t runMa, uint16_t ratedMa); // 0 < runMa <= ratedMa

}  // namespace stepper_math