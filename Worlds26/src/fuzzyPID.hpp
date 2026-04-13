#pragma once
#include <cmath>

class FuzzyPIDCore {
private:
    double baseKp = 0;
    double baseKi = 0;
    double baseKd = 0;

    double Kp = 0;
    double Ki = 0;
    double Kd = 0;

    double error = 0;
    double lastError = 0;
    double derivative = 0;
    double integralSum = 0;

    double dt = 10;

    
    double NL(double x);
    double NS(double x);
    double ZE(double x);
    double PS(double x);
    double PL(double x); 

    void updateGains(double e, double de);

public:
    FuzzyPIDCore();
    FuzzyPIDCore(double kp, double ki, double kd);

    void setConstants(double kp, double ki, double kd);
    void setDt(double deltaTime);

    void resetIntegral();

    double output(double setpoint, double feedback);

    double getError() const;
    double getDerivative() const;
    double getIntegral() const;

    double getKp() const;
    double getKi() const;
    double getKd() const;
};