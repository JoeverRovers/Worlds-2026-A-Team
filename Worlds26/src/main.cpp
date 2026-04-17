/*
 ____ ________  ___________  ________  _____   
/_   /   __   \/_   \   _  \/   __   \/  _  \  
 |   \____    / |   /  /_\  \____    /  /_\  \ 
 |   |  /    /  |   \  \_/   \ /    /    |    \
 |___| /____/   |___|\_____  //____/\____|__  /
                           \/               \/ 
*/

#include "main.h"
#include <math.h>
#include <thread>
#include <chrono>
#include "PIDCore.hpp"
#include "FieldParams.hpp"
#include "threads.hpp"
#include "globals.hpp"
#include "paths.hpp"
#include "selection.hpp"



float exponential(int x)
{
    if (x >= 0) {
        return 1.2*pow(1.043, x) - 1.2+0.2*x;
    }
    else {
        //abs value it essentially to ensure it works for negative
        x = -x;
        return -(1.2*pow(1.043, x) - 1.2+0.2*x);
    }
}
bool isOpen;

double currentPower = 0.0;
double targetPower = 0.0;
double slewRate = 20.0;
int deltaTime = 20;
int rightX = 0;
Selection selection;

void updateSlewRate()
{
    double maxChange = 10;
    currentPower += std::clamp(targetPower-currentPower, -maxChange, maxChange);
    leftMotors.move(currentPower + rightX);
    rightMotors.move(currentPower - rightX);
}

// Set up screen
void screen()
{
    pros::Task screenTask([](){
        while (true)
        {
            pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
            pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
            pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
            pros::lcd::print(4, "dist Value: %d", frontSensor.get());
            pros::lcd::print(5, "left Value: %d", leftSensor.get());
            pros::lcd::print(6, "right Value: %d", rightSensor.get());
            pros::lcd::print(7, "Rejected reads: %d", rejectedReadingCounter);
            // if(isOpen) {
            //     master.print(0, 0, "SCORE");
            // } else {
            //     master.print(0, 0, "HOLD");
            // }
            // delay to save resources
            pros::delay(20);
        }
    });
}

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */

void initialize()
{
    pros::lcd::initialize(); // initialize brain screen
    chassis.calibrate();     // calibrate sensors
<<<<<<< HEAD
    //selection.initialize();
    //selection.drawButtons();
=======
    sunroof.set_value(true);
    // selection.initialize();
    // selection.drawButtons();
>>>>>>> dad4f61f288a829128ba30b9aeee9689271ab125
    // amclTask();
    // distanceSensorTask2();


    // distanceSensorTask();
    leftMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
    rightMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
    liftMotor.set_brake_mode_all(pros::E_MOTOR_BRAKE_COAST);
    scoreMotor.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    // chassis.moveToPoint(100, -14.5, 180); // set initial pose
}

/**
 * Runs while the robot is in the disabled state of Field Management System or
 * the VEX Competition Switch, following either autonomous or opcontrol. When
 * the robot is enabled, this task will exit.
 */
void disabled() {}

/**
 * Runs after initialize(), and before autonomous when connected to the Field
 * Management System or the VEX Competition Switch. This is intended for
 * competition-specific initialization routines, such as an autonomous selector
 * on the LCD.
 *
 * This task will exit when the robot is enabled and autonomous or opcontrol
 * starts.
 */

void competition_initialize()
{

}


/**
 * Runs the user autonomous code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the autonomous
 * mode. Alternatively, this function may be called in initialize or opcontrol
 * for non-competition testing purposes.
 *
 * If the robot is disabled or communications is lost, the autonomous task
 * will be stopped. Re-enabling the robot will restart the task, not re-start it
 * from where it left off.
 */

//Official autonomous code that runs in comp
void autonomous() {
    if (selection.selectedAuton == "SAWP") {
        Paths::rightSAWP();
    } else if (selection.selectedAuton == "L7") {
        Paths::leftSeven();
    } else if (selection.selectedAuton == "R7") {
        Paths::rightSeven();
    } else if (selection.selectedAuton == "L4") {
        Paths::leftFour();
    } else if (selection.selectedAuton == "R4") {
        Paths::rightFour();
    } else if (selection.selectedAuton == "L43") {
        Paths::leftFourThree();
    } else if (selection.selectedAuton == "R43") {
        Paths::rightFourThree();
    }
    // chassis.setPose(47.5, 0, 0);
    // pros::delay(2938928398298392);
    // distanceSensorTask();
    // Paths::autonSkills();
    
    
    // Paths::rightTry();
    // Paths::leftSeven();
    //Paths::leftSideElims();









    // Paths::rightSAWP();
    // leftPathRegionals();
    // Paths::rightPathRegionals();
    // Paths::rightPush();
    // Paths::leftPathRegionals();
    // Paths::leftSideElims();
    // backUp();
    // chassis.moveToPoint(22, 0, 2000, {.forwards = true, .minSpeed=50}, false);
    // chassis.turnToHeading(180, 100000000);
    // chassis.moveToPoint(0, 0, 111121000);
}

/**
 * Runs the operator control code. This function will be started in its own task
 * with the default priority and stack size whenever the robot is enabled via
 * the Field Management System or the VEX Competition Switch in the operator
 * control mode.
 *
 * If no competition control is connected, this function will run immediately
 * following initialize().
 *
 * If the robot is disabled or communications is lost, the
 * operator control task will be stopped. Re-enabling the robot will restart the
 * task, not resume it from where it left off.
 */

// teleop
void opcontrol() {
    sunroof.set_value(false);
    bool descoreIsActivated = false;
    bool blockerIsActivated = false;
    bool sunroofDown = false;
    bool matchLoaderIsActivated = false;
    bool scorePistonsIsActivated = false;
    bool midgoalActivated = false;
    float scoreResetInitialTime = 0;
<<<<<<< HEAD
    float scoreResetTime = 0.5f; //CHANGE THIS TO CHANGE THE TIME IT TAKES FOR THE SCORE PISTONS TO RE-ENGAGE AFTER SCORING.
    float pistonInitialTime = 0;
    float pistonActivationTime = 0.2f; //HOW LONG UNTIL PISTONS ACTIVATE AFTER SCORING MID
=======
    float scoreResetTime = 1000.5f; //CHANGE THIS TO CHANGE THE TIME IT TAKES FOR THE SCORE PISTONS TO RE-ENGAGE AFTER SCORING.
>>>>>>> dad4f61f288a829128ba30b9aeee9689271ab125
    // chassis.setPose(20, -23, 230);
    chassis.setPose(46, -14.5, 180);    
    setPoleError(INT_MAX);
    //amclTask();
    leftMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);
    rightMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_BRAKE);

    while (true) {
        // forceLocalize(sensData[2]); // back sensor
        float millis = pros::millis();
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R1)) {
            intake();
        } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_R2)) {
            outtake();
        } else if (master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
            blockerIsActivated = true;
            blocker(blockerIsActivated);
            scorePistonsIsActivated = true;
            scorePistonsActivate(scorePistonsIsActivated);
            score();
        } else if(master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)){
<<<<<<< HEAD
            scoreMid();
            

=======
            if (!firstMiddlePress) {
                firstMiddlePress = true;
                middleBufferInitialTime = millis;
            }
            if (millis - middleBufferInitialTime >= middleBufferTime) {
                scoreMid();
            }
>>>>>>> dad4f61f288a829128ba30b9aeee9689271ab125
            scorePistonsIsActivated = false;
            scorePistonsActivate(scorePistonsIsActivated);
        } else {
            intakeStop();
        }
        if (!master.get_digital(pros::E_CONTROLLER_DIGITAL_L1)) {
            blockerIsActivated = false;
            blocker(blockerIsActivated);
        }
        if (!scorePistonsIsActivated && !master.get_digital(pros::E_CONTROLLER_DIGITAL_L2)) {
            if (millis - scoreResetInitialTime >= scoreResetTime) {
                scoreResetInitialTime = millis;
                scorePistonsIsActivated = true;
                scorePistonsActivate(scorePistonsIsActivated);
            }
        } else {
            scoreResetInitialTime = millis;
        }

        if (scorePistonsIsActivated) {
            firstMiddlePress = false;
        }



        
        if (master.get_digital(pros::E_CONTROLLER_DIGITAL_B)){
            descore.set_value(false);
        } else {
            descore.set_value(true);
        }
        if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)){
            matchLoaderIsActivated = !matchLoaderIsActivated;
            matchLoaderActivate(matchLoaderIsActivated);
        }
        if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_X)){
            midgoalActivated = !midgoalActivated;
            midgoal.set_value(midgoalActivated);
        }
        if(master.get_digital(pros::E_CONTROLLER_DIGITAL_DOWN)){
            descore2.set_value(true);
        } else {
            descore2.set_value(false);
        }

        if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_UP)){
            sunroofDown = !sunroofDown;
            sunroof.set_value(sunroofDown);
        }
        // if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_RIGHT)){
        //     forceLocalize(sensData[1]); // right sensor
        // }
        // if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_LEFT)){
        //     forceLocalize(sensData[0]); // left sensor
        // }
        // if(master.get_digital_new_press(pros::E_CONTROLLER_DIGITAL_Y)){
        //     doubleParkIsActivated = !doubleParkIsActivated;
        //     doublePark(doubleParkIsActivated);
        // }

        targetPower = master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        updateSlewRate();

        rightX = master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X)*0.65;

        pros::delay(20);
    }
}
