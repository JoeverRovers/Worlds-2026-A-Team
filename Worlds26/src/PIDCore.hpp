#ifndef PIDCORE_HPP
#define PIDCORE_HPP

#include <cmath> // For std::signbit

class PIDCore {
private:
    // PID constants
    double Kp, Kd, Ki, KpVel, KdVel, KiVel, Kf;

    // State variables
    double error, derivative, velocityDerivative;
    double integralSum = 0;
    double lastError = 0;
    double lastVelError = 0;

    // Fixed time step (dt)
    const double dt = 0.02; // 20ms

    // Output variables
    double outputPositionalValue = 0;
    double outputVelocityValue = 0;

    // Integral activation flag
    bool isIntegralActive = false; 

public:
    // Constructors
    PIDCore(double kp, double kd, double ki);
    PIDCore(double kp, double kd, double ki, double kf);
    PIDCore(double kp, double kd, double ki, double kpVel, double kdVel, double kiVel, double kf);
    PIDCore();

    // Methods to set constants
    void setConstant(double kp, double kd, double ki);
    void setConstant(double kp, double kd, double ki, double kf);

    // Integral management
    void integralReset();
    void activateIntegral();
    void deactivateIntegral();

    // Output functions
    double outputPositionalSignSwap(double setPoint, double feedback);
    double outputPositionalIntegralControl(double setPoint, double feedback);
    double outputPositional(double setPoint, double feedback);
    double outputPositionalCapped(double setPoint, double feedback, double integralCap);
    double outputPositional(double error);
    double outputPositionalFiltered(double error);
    double outputVelocity(double setVelocity, double feedback);
    double outputVelocity(double setVelocity, double feedback, double power);
    double cascadeOutput(double setPoint, double feedback, double setVelocity, double feedbackVelocity);

    // Getters
    double getIntegralSum() const;
    double getDerivative() const;
    double getVelocityDerivative() const;
    double getError() const;
    double getLastError() const;
    double getOutputPositionalValue() const;
    double getOutputVelocityValue() const;
};

#endif
