#include "stepper_math.h"
#include <math.h>

namespace stepper_math {

bool isValidMicrosteps(uint16_t ms) {
  return ms >= 1 && ms <= 256 && (ms & (ms - 1)) == 0;  // lũy thừa của 2
}

uint32_t stepsPerRev(uint16_t ms) {
  return isValidMicrosteps(ms) ? (uint32_t)FULL_STEPS_PER_REV * ms : 0;
}

uint32_t rpmToHalfPeriodUs(float rpm, uint16_t ms) {
  if (rpm <= 0.0f || !isValidMicrosteps(ms)) return 0;
  double stepsPerSec = (double)rpm * stepsPerRev(ms) / 60.0;
  double halfUs = 1e6 / stepsPerSec / 2.0;
  if (halfUs < (double)MIN_HALF_PERIOD_US) return 0;  // quá nhanh
  return (uint32_t)llround(halfUs);
}

uint32_t degreesToSteps(float deg, uint16_t ms) {
  if (!isValidMicrosteps(ms)) return 0;
  return (uint32_t)llround((double)fabsf(deg) / 360.0 * stepsPerRev(ms));
}

bool isCurrentSafe(uint16_t runMa, uint16_t ratedMa) {
  return runMa > 0 && runMa <= ratedMa;
}

}  // namespace stepper_math