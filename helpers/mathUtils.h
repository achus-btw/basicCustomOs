#pragma once

/* Returns the absolute value of an integer */
static inline int math_abs(int value) { return (value < 0) ? -value : value; }

/* Returns the absolute value of a float */
static inline float math_fabs(float value) {
  return (value < 0.0f) ? -value : value;
}

/* Returns the smaller of two integers */
static inline int math_min(int a, int b) { return (a < b) ? a : b; }

/* Returns the larger of two integers */
static inline int math_max(int a, int b) { return (a > b) ? a : b; }

/* Returns the smaller of two floats */
static inline float math_fmin(float a, float b) { return (a < b) ? a : b; }

/* Returns the larger of two floats */
static inline float math_fmax(float a, float b) { return (a > b) ? a : b; }

/* Clamps an integer value between a low and high bound */
static inline int math_clamp(int value, int low, int high) {
  if (value < low)
    return low;
  if (value > high)
    return high;
  return value;
}

/* Clamps a float value between a low and high bound */
static inline float math_fclamp(float value, float low, float high) {
  if (value < low)
    return low;
  if (value > high)
    return high;
  return value;
}

/* Linear interpolation between start and end by weight t [0.0f, 1.0f] */
static inline float math_lerp(float start, float end, float t) {
  return start + t * (end - start);
}

/* Fast inverse square root (1 / sqrt(x)) using compiler builtins
   Falls back to a standard bit-hack if not compiled with GCC/Clang */

/* Floating-point absolute error check for safe comparisons */
static inline int math_approx_equal(float a, float b, float epsilon) {
  return math_fabs(a - b) <= epsilon;
}
