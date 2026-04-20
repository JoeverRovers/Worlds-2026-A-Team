#ifndef GLOBALS_HPP
#define GLOBALS_HPP

#include "pros/apix.h"
#include "PIDCore.hpp"
#include "FieldParams.hpp"


extern int selectedAuto;
extern std::string color;
// --- Motors ---
extern pros::MotorGroup leftMotors;
extern pros::MotorGroup rightMotors;
extern pros::Motor liftMotor;
extern pros::Motor scoreMotor;

// --- Sensors ---
extern pros::Distance leftSensor;
extern pros::Distance rightSensor;
extern pros::Distance frontSensor;
extern pros::Distance backSensor;

extern pros::Rotation r_enc;
extern pros::Rotation h_enc;
extern pros::Rotation wm_enc;

extern pros::Imu imu;
extern pros::Optical colourSens;
extern pros::Controller master;

// --- Pneumatics ---
extern pros::adi::DigitalOut descore;
extern pros::adi::DigitalOut descore2;
extern pros::adi::DigitalOut scorePistons;
extern pros::adi::DigitalOut matchLoader;
extern pros::adi::DigitalOut sunroof;
extern pros::adi::DigitalOut odomLift;
extern pros::adi::DigitalOut midgoal;

// --- Drivetrain & Odometry ---
// Drivetrain
extern lemlib::Drivetrain drivetrain;

// Tracking wheels
extern lemlib::TrackingWheel horizontal_tracking_wheel;
extern lemlib::TrackingWheel vertical_tracking_wheel;

// Odometry sensors struct
extern lemlib::OdomSensors sensors;

// Controller settings
extern lemlib::ControllerSettings lateralController;
extern lemlib::ControllerSettings angularController;

// Chassis
extern lemlib::Chassis chassis;


extern sensorData sensData[3];
extern void backUp();

extern void descoreActivate(bool isActivated);
extern void matchLoaderActivate(bool isActivated); 
extern void doublePark(bool isActivated);
extern void intake();
extern void outtake();
extern void blocker(bool isActivated);
extern void scoreMid();
extern void intakeStop();
extern void score();
extern void scorePistonsActivate(bool isActivated);
extern void forceAlign(float angle);
extern void antiJamScore(int time);
extern void scoreMidSlow();

#endif  // GLOBALS_HPP
