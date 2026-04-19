#include "globals.hpp"
#include <math.h>
#include <algorithm>
#include <cmath>

// --- Motor Definitions ---
// Note: The negative port numbers indicate reversed motors.
pros::MotorGroup leftMotors({1, -2,- 3}, pros::MotorGearset::blue);
pros::MotorGroup rightMotors({12, 15, -16}, pros::MotorGearset::blue);

pros::Motor liftMotor(11, pros::MotorGearset::blue);
pros::Motor scoreMotor(4, pros::MotorGearset::blue);

// --- Pneumatic Definitions ---
pros::adi::DigitalOut descore('D');
pros::adi::DigitalOut descore2('B');
pros::adi::DigitalOut midgoal('D');
pros::adi::DigitalOut matchLoader('G');
pros::adi::DigitalOut sunroof('A');
pros::adi::DigitalOut blockerPistons('H');
pros::adi::DigitalOut scorePistons('E'); //placeholder

// eason wang is athleticer than chris

// --- Sensor Definitions ---
pros::Distance leftSensor(8);
pros::Distance rightSensor(17);
pros::Distance frontSensor(9);
// pros::Distance backSensor(19);

pros::Rotation r_enc(-5);
// pros::Rotation h_enc(-18);

pros::Imu imu(10);
pros::Controller master(pros::E_CONTROLLER_MASTER);

int selectedAuto = -1;
std::string color = "";


// --- PID Controller ---

// --- Drivetrain & Odometry ---
// Create the drivetrain object using your left and right motor groups.
lemlib::Drivetrain drivetrain{
    &leftMotors,                // left drivetrain motors
    &rightMotors,               // right drivetrain motors
    11,                       // track width
    lemlib::Omniwheel::NEW_325, // wheel diameter (or type)
    450,                        // wheel rpm
    2                           // chase power
};

// Tracking wheels
// lemlib::TrackingWheel horizontal_tracking_wheel(&h_enc, lemlib::Omniwheel::NEW_2, 2.25);
lemlib::TrackingWheel vertical_tracking_wheel(&r_enc, lemlib::Omniwheel::NEW_275, -1.5);

// Odometry sensors struct
lemlib::OdomSensors sensors{
    &vertical_tracking_wheel, // vertical tracking wheel
    nullptr,                  // second vertical wheel (unused)
    nullptr,//&horizontal_tracking_wheel, // horizontal tracking wheel
    nullptr,                  // second horizontal wheel (unused)
    &imu                      // inertial sensor
};


// PID controller settings for lateral and angular movement
lemlib::ControllerSettings lateralController(
    8.75, // proportional gain (kP)
    0.001, // integral gain (kI)
    14, // derivative gain (kD)
    3, // anti windup
    1, // small error range, in inches
    100, // small error range timeout, in milliseconds
    3, // large error range, in inches
    500, // large error range timeout, in milliseconds
    15 // maximum acceleration (slew)
);

lemlib::ControllerSettings angularController(
    4, // proportional gain (kP)
    0.001, // integral gain (kI)
    30, // derivative gain (kD)
    3, // anti windup
    1, // small error range, in inches
    100, // small error range timeout, in milliseconds
    3, // large error range, in inches
    500, // large error range timeout, in milliseconds
    15 // maximum acceleration (slew)
);

// Create the chassis using the drivetrain, controller settings, and sensors.
lemlib::Chassis chassis(drivetrain, lateralController, angularController, sensors);

// --- Sensor Data Array ---
// Each sensorData element stores the sensor and its offsets.
sensorData sensData[3] = { //sensor, centdist, linoffset, angoffset
    { leftSensor, 5.0, -1.5, 270 },
    { rightSensor, 5.0,  1.5, 90 },
    { frontSensor, 6.5,  3.0, 0 }
};

void intake() {
    // holder.set_value(false);
    liftMotor.move(127);
    scoreMotor.move(30);
}

void score() {
    // holder.set_value(false);
    liftMotor.move(127);
    scoreMotor.move(-127);
}

void outtake() {
    // holder.set_value(false);
    liftMotor.move(-100);
    scoreMotor.move(100);
}

void scoreMid() {
    liftMotor.move(127);
    scoreMotor.move(-127);
}

// void doublePark(bool isActivated) {
//     doubleParkPistons.set_value(isActivated);
// }

void blocker(bool isActivated) {
    blockerPistons.set_value(isActivated);
}

void intakeStop() {
    // holder.set_value(false);
    liftMotor.move(0);
    scoreMotor.move(0);
}

void descoreActivate(bool isActivated){
    descore.set_value(isActivated);
}

void scorePistonsActivate(bool isActivated){
    scorePistons.set_value(isActivated);
}

void matchLoaderActivate(bool isActivated){
    matchLoader.set_value(isActivated);
}

void backUp(){
    chassis.tank(40, 40);
    pros::delay(200);
    chassis.tank(0, 0);
}

void forceAlign(float angle) { //EXPERIMENTAL
    float start = pros::millis();
    float heading = imu.get_heading();
    while (pros::millis() - start < 200 && abs(angle-heading) > 5) {
        float heading = imu.get_heading();
        if (heading > angle + 5) {
            chassis.tank(0,127);
        } else if (heading < angle - 5) {
            chassis.tank(127,0);
        }
        pros::delay(20);
    }
    chassis.tank(127,127);
    pros::delay(200);
    chassis.tank(0,0);
}

void antiJamScore(int time) { //EXPERIMENTAL
    float start = pros::millis();
    while (pros::millis() - start < time) {
        score();
        if (abs(liftMotor.get_actual_velocity()) < 5) {
            outtake();
            start += 100;
            pros::delay(100);
        }
        pros::delay(20);

    }
}