#include "PIDCore.hpp"

// Constructors
PIDCore::PIDCore(double kp, double kd, double ki) : Kp(kp), Kd(kd), Ki(ki) {}
PIDCore::PIDCore(double kp, double kd, double ki, double kf) : Kp(kp), Kd(kd), Ki(ki), Kf(kf) {}
PIDCore::PIDCore(double kp, double kd, double ki, double kpVel, double kdVel, double kiVel, double kf)
    : Kp(kp), Kd(kd), Ki(ki), KpVel(kpVel), KdVel(kdVel), KiVel(kiVel), Kf(kf) {}
PIDCore::PIDCore() {}

// Set PID constants
void PIDCore::setConstant(double kp, double kd, double ki) {
    Kp = kp;
    Kd = kd;
    Ki = ki;
}



void PIDCore::setConstant(double kp, double kd, double ki, double kf) {
    Kp = kp;
    Kd = kd;
    Ki = ki;
    Kf = kf;
}

// Integral management
void PIDCore::integralReset() {
    integralSum = 0;
}

void PIDCore::activateIntegral() {
    isIntegralActive = true;
}

void PIDCore::deactivateIntegral() {
    isIntegralActive = false;
}

// Output functions
double PIDCore::outputPositionalSignSwap(double setPoint, double feedback) {
    error = setPoint - feedback;
    double absError = std::abs(error);
    derivative = (error - lastError) / dt;
    if (std::signbit(integralSum) != std::signbit(error) || absError > 1600 || absError < 250) {
        integralSum = 0;
    }
    integralSum += error * dt;
    lastError = error;
    outputPositionalValue = (error * Kp) + (derivative * Kd) + (integralSum * Ki);
    return outputPositionalValue;
}

double PIDCore::outputPositionalIntegralControl(double setPoint, double feedback) {
    error = setPoint - feedback;
    derivative = (error - lastError) / dt;
    if (isIntegralActive) {
        integralSum += error * dt;
    } else {
        integralSum = 0;
    }
    lastError = error;
    outputPositionalValue = (error * Kp) + (derivative * Kd) + (integralSum * Ki);
    return outputPositionalValue;
}

double PIDCore::outputPositional(double setPoint, double feedback) {
    error = setPoint - feedback;
    derivative = (error - lastError) / dt;
    integralSum += error * dt;
    lastError = error;
    outputPositionalValue = (error * Kp) + (derivative * Kd) + (integralSum * Ki);
    return outputPositionalValue;
}

double PIDCore::outputPositionalCapped(double setPoint, double feedback, double integralCap) {
    error = setPoint - feedback;
    derivative = (error - lastError) / dt;
    integralSum += error * dt;
    if (std::abs(integralSum) > integralCap) {
        integralSum = integralCap * std::copysign(1.0, integralSum);
    }
    lastError = error;
    outputPositionalValue = (error * Kp) + (derivative * Kd) + (integralSum * Ki);
    return outputPositionalValue;
}

double PIDCore::outputPositional(double error) {
    this->error = error;
    derivative = (error - lastError) / dt;
    lastError = error;
    return (error * Kp) + (derivative * Kd);
}

double PIDCore::outputPositionalFiltered(double error) {
    this->error = error;
    derivative = (error - lastError) / dt;
    lastError = error;
    return (error * Kp) + (derivative * Kd);
}

double PIDCore::outputVelocity(double setVelocity, double feedback) {
    error = setVelocity - feedback;
    integralSum += error * dt;
    velocityDerivative = (error - lastVelError) / dt;
    lastVelError = error;
    return (error * KpVel) + (velocityDerivative * KdVel) + (integralSum * KiVel) + (Kf * feedback);
}

double PIDCore::outputVelocity(double setVelocity, double feedback, double power) {
    error = setVelocity - feedback;
    integralSum += error * dt;
    derivative = (error - lastVelError) / dt;
    lastVelError = error;
    return power + (error * KpVel) + (derivative * KdVel) + (integralSum * KiVel);
}

double PIDCore::cascadeOutput(double setPoint, double feedback, double setVelocity, double feedbackVelocity) {
    outputPositionalValue = outputPositional(setPoint, feedback);
    outputVelocityValue = outputVelocity(setVelocity, feedbackVelocity);
    return outputPositionalValue + outputVelocityValue;
}

// Getters
double PIDCore::getIntegralSum() const {
    return integralSum;
}

double PIDCore::getDerivative() const {
    return derivative;
}

double PIDCore::getVelocityDerivative() const {
    return velocityDerivative;
}

double PIDCore::getError() const {
    return error;
}

double PIDCore::getLastError() const {
    return lastError;
}

double PIDCore::getOutputPositionalValue() const {
    return outputPositionalValue;
}

double PIDCore::getOutputVelocityValue() const {
    return outputVelocityValue;
}