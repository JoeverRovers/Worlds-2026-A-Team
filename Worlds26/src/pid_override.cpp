// #include "lemlib/pid.hpp"
// #include "pros/llemu.hpp"
// #include <cmath>

// namespace pid_override {

// float fuzzyScaleP(float error, float derivative) {
//     float absErr = std::fabs(error);
//     if (absErr > 50.0f) return 1.5f;
//     if (absErr > 20.0f) return 1.2f;
//     if (absErr > 5.0f)  return 1.0f;
//     return 0.6f;
// }

// float fuzzyScaleI(float error) {
//     return std::fabs(error) < 10.0f ? 1.2f : 0.2f;
// }

// float fuzzyScaleD(float derivative) {
//     float absD = std::fabs(derivative);
//     if (absD > 50.0f) return 1.5f;
//     if (absD > 20.0f) return 1.2f;
//     return 0.8f;
// }

// }

// namespace lemlib {

// PID::PID(float kP, float kI, float kD, float windupRange, bool signFlipReset)
//     : kP(kP),
//       kI(kI),
//       kD(kD),
//       windupRange(windupRange),
//       signFlipReset(signFlipReset) {}

// float PID::update(const float error) {
//     pros::lcd::print(0, "PID OVERRIDE ACTIVE err=%.1f", error);

//     const float derivative = error - prevError;

//     integral += error;

//     if (signFlipReset && ((error > 0.0f && prevError < 0.0f) ||
//                           (error < 0.0f && prevError > 0.0f)))
//         integral = 0.0f;

//     if (windupRange != 0.0f && std::fabs(error) > windupRange)
//         integral = 0.0f;

//     prevError = error;

//     return error      * kP * pid_override::fuzzyScaleP(error, derivative)
//          + integral   * kI * pid_override::fuzzyScaleI(error)
//          + derivative * kD * pid_override::fuzzyScaleD(derivative);
// }

// void PID::reset() {
//     integral = 0.0f;
//     prevError = 0.0f;
// }

// }
