#include "FuzzyPID.hpp"

FuzzyPIDCore::FuzzyPIDCore() {}

FuzzyPIDCore::FuzzyPIDCore(double kp, double ki, double kd)
    : baseKp(kp), baseKi(ki), baseKd(kd) {}

void FuzzyPIDCore::setConstants(double kp, double ki, double kd) {
    baseKp = kp;
    baseKi = ki;
    baseKd = kd;
}

void FuzzyPIDCore::resetIntegral() {
    integralSum = 0;
}

double FuzzyPIDCore::NL(double x) { return std::max(0.0, std::min(1.0, -x)); }
double FuzzyPIDCore::NS(double x) { return std::max(0.0, 1 - std::abs(x + 0.5)); }
double FuzzyPIDCore::ZE(double x) { return std::max(0.0, 1 - std::abs(x)); }
double FuzzyPIDCore::PS(double x) { return std::max(0.0, 1 - std::abs(x - 0.5)); }
double FuzzyPIDCore::PL(double x) { return std::max(0.0, std::min(1.0, x)); }

void FuzzyPIDCore::updateGains(double e, double de) {
    double ne = std::tanh(e / 100.0);
    double nde = std::tanh(de / 100.0);

    double ePL = PL(ne);
    double eNL = NL(ne);
    double eZE = ZE(ne);

    double dePL = PL(nde);
    double deNL = NL(nde);

    Kp = baseKp * (1 + 1.5 * (ePL + eNL));

    Ki = baseKi * (1 + 1.0 * eZE);

    Kd = baseKd * (1 + 1.5 * (dePL + deNL));
}

double FuzzyPIDCore::output(double setpoint, double feedback) {
    error = setpoint - feedback;
    derivative = (error - lastError) / dt;

    updateGains(error, derivative);

    integralSum += error * dt;

    lastError = error;

    return (Kp * error) + (Ki * integralSum) + (Kd * derivative);
}

void FuzzyPIDCore::setDt(double deltaTime) {
    dt = deltaTime;
}

double FuzzyPIDCore::getError() const {
    return error;
}

double FuzzyPIDCore::getDerivative() const {
    return derivative;
}

double FuzzyPIDCore::getIntegral() const {
    return integralSum;
}

double FuzzyPIDCore::getKp() const {
    return Kp;
}

double FuzzyPIDCore::getKi() const {
    return Ki;
}

double FuzzyPIDCore::getKd() const {
    return Kd;
}