#include "globals.hpp"
#include "paths.hpp"
#include <math.h>
#include "threads.hpp"

// All routines below assume that helper functions like ____ are defined in globals.hpp
namespace Paths {


void rightSeven () {
    sunroof.set_value(false);
    scorePistons.set_value(true);
    setPoleError(2.5);
    chassis.setPose(46, 13, 270);
    forceLocalize(sensData[1]);

    intake();

    chassis.moveToPose(25, 21, 320, 3000, {.minSpeed=70, .earlyExitRange = 2}, true);
    chassis.waitUntil(19);
    matchLoaderActivate(true);
    chassis.turnToPoint(48, 48, 1000, {.forwards=true, .minSpeed=20, .earlyExitRange=5}, false);
    matchLoaderActivate(false);
    chassis.moveToPoint(48, 45.8, 3000, {.forwards = true, .minSpeed=20, .earlyExitRange=5}, true);
    chassis.turnToHeading(90, 2000, {.minSpeed=20}, false);
    pros::delay(100);
    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);
    // chassis.moveToPoint(30.0, -48.0, 2000, {.forwards = false, .minSpeed=40}, false);
    // pros::delay(100);
    
    matchLoaderActivate(true);
    chassis.moveToPoint(58.8, 48.3, 800, {.forwards = true, .maxSpeed=70}, false);
    chassis.moveToPoint(59.1, 48.3, 200, {.forwards = true, .maxSpeed=70}, false);
    chassis.waitUntilDone();
    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);
    chassis.turnToHeading(90, 1000, {.minSpeed=20}, false);

    chassis.moveToPoint(30, 48, 2000, {.forwards = false, .minSpeed=60}, false);
    outtake();
    pros::delay(100);
    score();
    matchLoaderActivate(false);
    pros::delay(1200);
    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);

    // leftMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    // rightMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    chassis.moveToPoint(36, 58.9, 3000, {.forwards = true, .minSpeed=20, .earlyExitRange=2}, false);
    chassis.turnToHeading(95, 1000, {.minSpeed=20, .earlyExitRange=2}, false);
    chassis.moveToPoint(12, 57.5, 2000, {.forwards = false, .minSpeed=50}, false);
    chassis.waitUntilDone();
    leftMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    rightMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    // forceLocalize(sensData[1]);
    // forceLocalize(sensData[2]);
    //push
}

void leftSeven() {
    sunroof.set_value(false);
    scorePistons.set_value(true);
    setPoleError(2.5);
    chassis.setPose(46, -13, 270);
    forceLocalize(sensData[0]);

    intake();

    chassis.moveToPose(25, -21, 220, 3000, {.minSpeed=70, .earlyExitRange = 2}, true);
    chassis.waitUntil(19);
    matchLoaderActivate(true);
    chassis.turnToPoint(48, -48, 1000, {.forwards=true, .minSpeed=20, .earlyExitRange=5}, false);
    matchLoaderActivate(false);
    chassis.moveToPoint(48, -45.8, 3000, {.forwards = true, .minSpeed=20, .earlyExitRange=5}, true);
    chassis.turnToHeading(90, 2000, {.minSpeed=20}, false);
    pros::delay(100);
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);
    // chassis.moveToPoint(30.0, -48.0, 2000, {.forwards = false, .minSpeed=40}, false);
    // pros::delay(100);
    
    matchLoaderActivate(true);
    chassis.moveToPoint(58.8, -48.3, 800, {.forwards = true, .maxSpeed=70}, false);
    chassis.moveToPoint(59.1, -48.3, 200, {.forwards = true, .maxSpeed=70}, false);
    chassis.waitUntilDone();
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);
    chassis.turnToHeading(90, 1000, {.minSpeed=20}, false);

    chassis.moveToPoint(30, -48, 2000, {.forwards = false, .minSpeed=60}, false);
    outtake();
    pros::delay(100);
    score();
    matchLoaderActivate(false);
    pros::delay(1200);
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);

    // leftMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    // rightMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    chassis.moveToPoint(36, -38.9, 3000, {.forwards = true, .minSpeed=20, .earlyExitRange=2}, false);
    chassis.turnToHeading(85, 1000, {.minSpeed=20, .earlyExitRange=2}, false);
    chassis.moveToPoint(14, -38.0, 2000, {.forwards = false, .minSpeed=50}, false);
    chassis.waitUntilDone();
    leftMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    rightMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    // forceLocalize(sensData[1]);
    // forceLocalize(sensData[2]);
    //push
}













void leftFourThree() {
    sunroof.set_value(false);
    scorePistons.set_value(false);
    setPoleError(2.5);
    chassis.setPose(45, -13, 270);
    forceLocalize(sensData[0]);
    // forceLocalize(sensData[3]);
    chassis.turnToHeading(255, 1000, {.minSpeed=20, .earlyExitRange=2}, false);
    // amclTask();
    intake();

    chassis.moveToPoint(29, -21, 3000, {.forwards = true, .minSpeed=20, .earlyExitRange=0}, true);
    // forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);
    pros::delay(700);
    matchLoaderActivate(true);
    chassis.turnToPoint(14, -12, 1000, {.forwards=false}, false);
    // matchLoaderActivate(false);
    chassis.moveToPoint(14, -12, 1000, {.forwards = false, .minSpeed=20, .earlyExitRange=1}, false);
    scoreMid();
    pros::delay(700);
    
    intake();
    chassis.turnToPoint(48, -48, 1000, {.forwards=true, .minSpeed=20, .earlyExitRange=3}, false);
    // matchLoaderActivate(false);
    chassis.moveToPoint(48, -45.5, 3000, {.forwards = true, .minSpeed=15, .earlyExitRange=3}, true);
    chassis.turnToHeading(90, 2000, {.minSpeed=20}, false);
    pros::delay(100);
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);
    // chassis.moveToPoint(30.0, -48.0, 2000, {.forwards = false, .minSpeed=40}, false);
    // pros::delay(100);
    
    matchLoaderActivate(true);
    chassis.moveToPoint(58.8, -48, 600, {.forwards = true, .maxSpeed=70}, false);
    chassis.moveToPoint(59.1, -48, 200, {.forwards = true, .maxSpeed=70}, false);
    chassis.waitUntilDone();
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);
    chassis.turnToHeading(90, 200, {.minSpeed=20}, false);

    scorePistons.set_value(true);
    chassis.moveToPoint(29.5, -48, 2000, {.forwards = false, .minSpeed=60}, false);
    outtake();
    pros::delay(100);
    score();
    matchLoaderActivate(false);
    pros::delay(1200);
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);

    // leftMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    // rightMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    chassis.moveToPoint(37, -38, 3000, {.forwards = true, .minSpeed=20, .earlyExitRange=1}, false);
    chassis.turnToHeading(90, 1000, {.minSpeed=20, .earlyExitRange=2}, false);
    chassis.moveToPoint(14, -36.5, 2000, {.forwards = false, .minSpeed=50}, false);
    intakeStop();
    chassis.waitUntilDone();
    leftMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    rightMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
}

void rightFourThree() {
    sunroof.set_value(false);
    scorePistons.set_value(false);
    setPoleError(2.5);
    chassis.setPose(-45, -13, 90); // 270 -> 90
    forceLocalize(sensData[0]);

    chassis.turnToHeading(105, 1000, {.minSpeed=20, .earlyExitRange=2}, false); // 255 -> 105
    intake();

    chassis.moveToPoint(-29, -21, 3000, {.forwards = true, .minSpeed=20, .earlyExitRange=0}, true);
    forceLocalize(sensData[1]);
    pros::delay(700);

    matchLoaderActivate(true);
    pros::delay(100);
    matchLoaderActivate(false);
    chassis.turnToPoint(-14, -12, 1000, {}, false);
    chassis.moveToPoint(-14, -12, 1000, {.minSpeed=20, .earlyExitRange=1}, false);

    outtake();
    pros::delay(700);

    intake();
    chassis.turnToPoint(-48, -48, 1000, {.forwards=true, .minSpeed=20, .earlyExitRange=3}, false);
    chassis.moveToPoint(-48, -45.5, 3000, {.forwards = true, .minSpeed=15, .earlyExitRange=3}, true);

    chassis.turnToHeading(270, 2000, {.minSpeed=20}, false); // 90 -> 270
    pros::delay(100);

    forceLocalize(sensData[2]);
    forceLocalize(sensData[1]);

    matchLoaderActivate(true);
    chassis.moveToPoint(-58.8, -48, 600, {.forwards = true, .maxSpeed=70}, false);
    chassis.moveToPoint(-59.1, -48, 200, {.forwards = true, .maxSpeed=70}, false);

    chassis.waitUntilDone();
    forceLocalize(sensData[2]);
    forceLocalize(sensData[1]);

    chassis.turnToHeading(270, 200, {.minSpeed=20}, false);

    scorePistons.set_value(true);
    chassis.moveToPoint(-29.5, -48, 2000, {.forwards = false, .minSpeed=60}, false);

    outtake();
    pros::delay(100);
    score();

    matchLoaderActivate(false);
    pros::delay(1200);

    forceLocalize(sensData[2]);
    forceLocalize(sensData[1]);

    chassis.moveToPoint(-37, -38, 3000, {.forwards = true, .minSpeed=20, .earlyExitRange=1}, false);

    chassis.turnToHeading(270, 1000, {.minSpeed=20, .earlyExitRange=2}, false);

    chassis.moveToPoint(-14, -36.5, 2000, {.forwards = false, .minSpeed=50}, false);

    intakeStop();
    chassis.waitUntilDone();

    leftMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
    rightMotors.set_brake_mode_all(pros::E_MOTOR_BRAKE_HOLD);
}

void leftFour() {
    chassis.setPose(0,0,0);
    chassis.moveToPoint(0,24,10000);
    chassis.turnToHeading(90, 10000);
    chassis.moveToPoint(24,24,10000);
    chassis.turnToHeading(180, 10000);
    chassis.moveToPoint(24,0,10000);
    chassis.turnToHeading(270, 10000);
    chassis.moveToPoint(0,0,10000);
}

void rightFour() {
    
}


void rightSAWP() {
    setPoleError(2.8);
    chassis.setPose(48, 16, 0);
    sunroof.set_value(false);
    scorePistons.set_value(true);
    intake();
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);

    chassis.moveToPoint(48, 43, 1500, {.forwards=true, .maxSpeed=70, .minSpeed = 5}, false);
    forceLocalize(sensData[2]);
    matchLoaderActivate(true);
    chassis.turnToHeading(90, 1000, {.minSpeed=5, .earlyExitRange=2}, false);

    pros::delay(100);
    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);

    chassis.moveToPoint(64, 48, 700, {.forwards = true, .maxSpeed=70}, false);
    chassis.moveToPoint(65, 48, 200, {.forwards = true, .maxSpeed=70}, false);  

    chassis.waitUntilDone();
    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);
    chassis.turnToHeading(90, 200, {.minSpeed=20}, false);
    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);

    scorePistons.set_value(true);
    chassis.moveToPoint(29.5, 48.25, 2000, {.forwards = false, .minSpeed=60}, false);
    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);
    score();
    pros::delay(800);
    matchLoaderActivate(false);
    intake();

    chassis.moveToPoint(42, 48, 2000, {.forwards = true, .minSpeed=20, .earlyExitRange=2}, false);
    chassis.turnToPoint(24, 23, 1000, {.forwards=true, .minSpeed=20, .earlyExitRange=2}, false);
    chassis.moveToPoint(24, 23, 2000, {.forwards=true, .minSpeed=20, .earlyExitRange=2}, true);
    chassis.waitUntil(13);
    matchLoaderActivate(true);
    chassis.turnToPoint(23, -20, 1000, {.forwards=true, .minSpeed=20, .earlyExitRange=2}, false);
    forceLocalize(sensData[0]);

    matchLoaderActivate(false);
    chassis.moveToPoint(26, -18, 2000, {.forwards=true, .minSpeed=20, .earlyExitRange=2}, true);
    chassis.waitUntil(20);
    matchLoaderActivate(true);
    

    chassis.moveToPoint(48, -40, 2000, {.forwards=true, .minSpeed=20, .earlyExitRange=0}, false);


    //chassis.turnToPoint(27, -46, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=0}, false);
    chassis.turnToHeading(90,500,{.minSpeed=20, .earlyExitRange=0}, false);
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);
    chassis.moveToPoint(27.5, -46.5, 2000, {.forwards=false, .minSpeed=65}, false);
    score();
    pros::delay(900);
    intake();
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);

    //matchLoaderActivate(true);
    chassis.moveToPoint(66.5, -48, 1200, {.forwards = true, .maxSpeed=55}, false);
    chassis.moveToPoint(69, -48, 400, {.forwards = true, .maxSpeed=55}, false);
    chassis.waitUntilDone();
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);
    chassis.turnToHeading(90, 200, {.minSpeed=20, .earlyExitRange=2}, false);
    chassis.moveToPoint(48, -48, 2000, {.forwards = true, .minSpeed=20, .earlyExitRange=2}, false);
    // forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);
    chassis.turnToPoint(12, -12, 1000, {.forwards=false, .minSpeed=20, .earlyExitRange=2}, false);
    scorePistons.set_value(false);
    liftMotor.move(0);
    chassis.moveToPoint(18, -18, 2000, {.forwards=false, .minSpeed=20, .earlyExitRange=2}, true);
    chassis.moveToPoint(12, -12, 2000, {.forwards = false, .minSpeed=20}, false);
    score();
}

// void rightPush() {
//     chassis.setPose(47, 11, 270);
//     chassis.turnToHeading(300, 1000, {.minSpeed=20}, false);
//     // amclTask();
//     intake();

//     chassis.moveToPoint(22, 22, 3000, {.forwards = true, .maxSpeed = 80, .minSpeed=20}, false);
//     pros::delay(100);
//     chassis.turnToHeading(225, 1000, {.minSpeed=20}, false);
//     chassis.moveToPoint(10, 10, 2000, {.forwards = false, .minSpeed=20}, false);
//     pros::delay(100);
//     scoreMid();
//     pros::delay(800);
    
//     chassis.moveToPoint(48, 49, 2000, {.forwards = true, .minSpeed=20}, false);
//     pros::delay(100);
//     chassis.turnToHeading(270, 2000, {.minSpeed=20}, false);
//     pros::delay(100);
//     // chassis.moveToPoint(30.0, -48.0, 2000, {.forwards = false, .minSpeed=40}, false);
//     // pros::delay(100);
//     matchLoaderActivate(true);
//     pros::delay(100);
//     chassis.moveToPoint(60, 49.0, 2000, {.forwards = true, .minSpeed=60}, false);

//     pros::delay(800);

//     chassis.moveToPoint(30.0, 49.0, 2000, {.forwards = false, .minSpeed=40}, false);
//     pros::delay(100);
//     blocker(true);
//     //push

// }













void autonSkills() {
    chassis.setPose(-63, 0, 270);
    descoreActivate(true);
    setPoleError(3.0);
    intake();

    chassis.tank(15, 15);
    pros::delay(200);
    chassis.tank(0, 0);
    pros::delay(100);
    
    chassis.tank(-15, -15);
    pros::delay(300);
    chassis.tank(40, 40);
    pros::delay(800);
    chassis.tank(-15, -15);
    pros::delay(400);
    chassis.tank(30, 30);
    pros::delay(600);
    chassis.tank(-15, -15);
    pros::delay(400);
    chassis.tank(30, 30);
    pros::delay(600);

    chassis.tank(-70, -70);
    pros::delay(800);
    chassis.tank(35, 15);
    pros::delay(700);
    chassis.tank(5, 25);
    pros::delay(500);
    

    distanceSensorTask();
    chassis.tank(0, 0);
    pros::delay(100);
    chassis.setPose(-45, 0, chassis.getPose().theta);
    forceLocalize(sensData[2]);
    forceLocalize(sensData[1]);
    forceLocalize(sensData[0]);
    pros::delay(200);
    
    
    // Move to middle goal
    chassis.moveToPoint(-36, 0, 2000, {.forwards = false, .maxSpeed=80, .minSpeed=10, .earlyExitRange=2}, false);
    forceLocalize(sensData[2]);

    chassis.turnToPoint(-14.5, 12.4, 1000, {.forwards=false}, false);

    chassis.moveToPoint(-14.5, 12.4, 3000, {.forwards=false}, false);
    chassis.turnToHeading(-45, 1000, {}, false);
    chassis.moveToPoint(-17.5, 17.5, 2000, {.forwards=true}, false);
    chassis.turnToPoint(-10.5, 10.5, 1000, {.forwards=false}, false);
    chassis.moveToPoint(-10.5, 10.5, 2000, {.forwards=false}, false);
    outtake();
    pros::delay(200);

    // Score middle goal
    liftMotor.move(-60);
    scoreMotor.move(-24);
    pros::delay(700);
    
    scoreMotor.move(-20);
    pros::delay(2200);



    intake();
    // blocker(true);
    // scoreMotor.move(-127);
    // -48 -48 180
    chassis.moveToPoint(-47, 48.3, 2000, {.forwards = true}, false);
    // turn to 270
    chassis.turnToHeading(270, 1000, {.minSpeed=15, .earlyExitRange=5}, false);
    // chassis.moveToPoint(-26, 48, 2000, {.forwards = false, .maxSpeed=80}, false);
    // blocker(false);
    // pros::delay(500);
    // blocker(true);
    // matchloader down
    matchLoaderActivate(true);
    forceLocalize(sensData[2]);
    forceLocalize(sensData[1]);
    chassis.moveToPoint(-28, 48, 1500, {.forwards = false, .maxSpeed=80, .minSpeed=40}, false);
    blocker(true);
    pros::delay(1000);

    // -60 -48
    blocker(false);
    intake();
    forceLocalize(sensData[2]);
    forceLocalize(sensData[1]);
    pros::delay(150);
    chassis.moveToPoint(-59.9, 48, 1000, {.forwards = true, .maxSpeed=60, .minSpeed=30}, false);
    chassis.moveToPoint(-60.1, 48, 1000, {.forwards = true, .maxSpeed=60, .minSpeed=30}, false);
    pros::delay(1200);


    // - 52 -48 forwards false
    chassis.moveToPoint(-52, 48, 2000, {.forwards = false, .minSpeed=20, .earlyExitRange=5}, false);
    pros::delay(100);
    intakeStop();
    // turn to 300
    chassis.turnToPoint(-36, 63, 1000, {.forwards=false, .minSpeed=10, .earlyExitRange=5}, false);
    
    pros::delay(100);
    // -36 -60 forwards false
    chassis.moveToPoint(-36, 63, 2000, {.forwards = false, .minSpeed=20, .earlyExitRange=5}, false);
    matchLoaderActivate(false);

    setPoleError(6.0);
    pros::delay(100);
    // turn to 270
    chassis.turnToHeading(270, 1000, {}, false);
    // 36 -60 forwards false
    chassis.moveToPoint(36, 63, 3000, {.forwards = false, .minSpeed=10, .earlyExitRange=5}, false);

    // turn to 240
    setPoleError(4.0);
    chassis.turnToPoint(48, 48.2, 1000, {.forwards=false, .minSpeed=5, .earlyExitRange=2}, false);
    
    // 48 -48 forwards false
    chassis.moveToPoint(48, 48.2, 2000, {.forwards = false}, false);
    // turn to 90
    chassis.turnToPoint(27.5, 48, 1000, {.forwards=false}, false);

    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);
    // 24 -48 forwards falsea
    chassis.moveToPoint(27.5, 48, 2000, {.forwards = false, .maxSpeed=80, .minSpeed=40}, false);
    // score
    intake();

    blocker(true);
    pros::delay(1800);
    // matchloader down
    matchLoaderActivate(true);
    forceLocalize(sensData[2]);
    forceLocalize(sensData[0]);
    pros::delay(100);
    blocker(false);
    // 60 -48 forwards true
    chassis.moveToPoint(58.3, 48, 2000, {.forwards = true, .maxSpeed=60,.minSpeed=30}, false);
    
    chassis.moveToPoint(58.5, 48, 2000, {.forwards = true, .maxSpeed=60,.minSpeed=40}, false);
    pros::delay(1400);



    // 24-48 forwards false
    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);
    chassis.moveToPoint(27.5, 48, 2000, {.forwards = false, .maxSpeed=80}, false);
    // score
    intake();
    blocker(true);
    pros::delay(1800);
    intakeStop();
    chassis.moveToPoint(42, 48, 2000, {.forwards = true}, false);
    blocker(false);
    chassis.turnToHeading(180, 1000, {}, false);
    matchLoaderActivate(false);




    // Second half
    chassis.moveToPoint(42, -48, 6000, {.forwards = true, .maxSpeed=105}, false);
    setPoleError(7.0);
    pros::delay(100);
    setPoleError(3.9);
    // chassis.moveToPoint(42, -48, 2000, {.forwards = false}, false);

    
    
    chassis.turnToPoint(59.1, -48, 1000, {}, false);
    intake();
    
    matchLoaderActivate(true);
    forceLocalize(sensData[1]);
    forceLocalize(sensData[2]);
    pros::delay(200);

    chassis.moveToPoint(58.5, -48, 2000, {.forwards = true, .maxSpeed=60, .minSpeed=40}, false);
    chassis.moveToPoint(58.7, -48, 2000, {.forwards = true, .maxSpeed=60, .minSpeed=40}, false);
    pros::delay(1200);

    chassis.moveToPoint(52, -48, 2000, {.forwards = false, .minSpeed=10, .earlyExitRange=5}, false);
    pros::delay(100);
    intakeStop();
    chassis.turnToPoint(36, -62, 1000, {.forwards=false, .minSpeed=10, .earlyExitRange=5}, false);
    matchLoaderActivate(false);
    chassis.moveToPoint(36, -62, 2000, {.forwards = false, .minSpeed=10, .earlyExitRange=5}, false);
    pros::delay(100);
    chassis.turnToHeading(90, 1000, {}, false);
    chassis.moveToPoint(-36, -62, 3000, {.forwards = false, .minSpeed=10, .earlyExitRange=5}, false);


    chassis.turnToPoint(-48, -47.5, 1000, {.forwards=false, .minSpeed=10, .earlyExitRange=5}, false);
    chassis.moveToPoint(-48, -47.5, 2000, {.forwards = false}, false);
    

    chassis.turnToPoint(-27.5, -48, 1000, {.forwards=false}, false);
    forceLocalize(sensData[2]);
    forceLocalize(sensData[0]);
    chassis.moveToPoint(-27.5, -48, 2000, {.forwards = false, .maxSpeed=70, .minSpeed=30}, false);
    intake();
    blocker(true);
    pros::delay(1800);
    blocker(false);
    matchLoaderActivate(true);
    pros::delay(100);
    forceLocalize(sensData[2]);
    forceLocalize(sensData[0]);
    
    
    chassis.moveToPoint(-58.8, -48, 2000, {.forwards = true, .maxSpeed=60, .minSpeed=40}, false);
    chassis.moveToPoint(-59.0, -48, 2000, {.forwards = true, .maxSpeed=60, .minSpeed=40}, false);
    pros::delay(1000);

    forceLocalize(sensData[0]);
    forceLocalize(sensData[2]);
    
    chassis.moveToPoint(-27.5, -48, 2000, {.forwards = false, .maxSpeed=70, .minSpeed=40}, false);
    matchLoaderActivate(false);
    intake();
    blocker(true);
    pros::delay(1800);
    blocker(false);
    setPoleError(1.0);
    chassis.moveToPoint(-44, -48, 2000, {}, false);
    chassis.turnToPoint(-67, -20, 1000, {.forwards=true, .minSpeed=20, .earlyExitRange=10}, false);
    chassis.moveToPoint(-67, -20, 2000, {.forwards=true, .minSpeed=20, .earlyExitRange=10}, false);
    chassis.turnToPoint(-68, 5, 1000, {.forwards=true, .minSpeed=20, .earlyExitRange=10}, false);
    chassis.moveToPoint(-68, 5, 2000, {.forwards = true, .minSpeed=80, .earlyExitRange=10}, false);
}

} // namespace Paths
































// c-bot
// void rightSAWP() {
//     chassis.setPose(49.7, 14, 0);
//     intake();

//     // 49.7 47.2
//     chassis.moveToPoint(49.7, 45.0, 2000, {.forwards = true, .minSpeed=5}, false);
//     // 90
//     chassis.turnToHeading(90, 1000, {.minSpeed = 5}, false);
//     matchLoaderActivate(true);
//     pros::delay(100);

    
//     // 60.4 45.2
//     chassis.moveToPoint(60, 45.0, 800, {.forwards = true, .minSpeed=80}, false);
//     pros::delay(100);

//     chassis.moveToPoint(44.7, 46.0, 2000, {.forwards = false, .minSpeed=20, .earlyExitRange=5}, false);
//     pros::delay(100);
//     matchLoaderActivate(false);
//     // chassis.turnToHeading(180, 2000, {.minSpeed = 5}, false);
//     chassis.turnToHeading(270, 2000, {.minSpeed = 20, .earlyExitRange=5}, false);
//     pros::delay(100);
//     chassis.moveToPoint(30, 47.2, 1000, {.forwards = true, .minSpeed=20, .earlyExitRange=5}, false);

//     outtake();
//     pros::delay(200);
//     intake();
//     pros::delay(1300);

//     // 49.1 46
//     chassis.moveToPoint(46, 46, 2000, {.forwards = false, .minSpeed=5, .earlyExitRange=5}, false);
//     pros::delay(100);
//     // theta -136
//     chassis.turnToHeading(225, 1000, {.minSpeed = 20}, false);
//     pros::delay(100);

//     chassis.moveToPoint(20, 20, 2500, {.forwards = true, .maxSpeed=80, .minSpeed=40, .earlyExitRange=5}, true);
//     pros::delay(2000);
//     intakeStop();
//     // 11.6 9.9
//     chassis.moveToPoint(11, 11, 1000, {.forwards = true, .maxSpeed=80, .minSpeed=5}, false);
//     liftMotor.move(100);
//     pros::delay(502039020);
//     // 18.4 12.8 180
//     chassis.moveToPoint(24, 24, 2000, {.forwards = false, .minSpeed=5, .earlyExitRange=5}, false);
//     // intake();
//     pros::delay(100);
//     chassis.turnToHeading(186, 1000, {.minSpeed = 20}, false);
//     pros::delay(100);
//     holder.set_value(false);
//     chassis.moveToPoint(22, -25, 3000, {.forwards = true, .maxSpeed = 70, .minSpeed=20, .earlyExitRange=5}, true);
//     pros::delay(1000);
//     intakeStop();


//     pros::delay(100);
//     chassis.turnToHeading(315, 1000, {.minSpeed = 20, .earlyExitRange=5}, false);
//     pros::delay(100);
//     matchLoaderActivate(true);
//     chassis.moveToPose(12, -12, 315, 3000, {.forwards = true, .minSpeed=80, .earlyExitRange=5}, false);
//     intake();
// }

// void leftSAWP() {
//     chassis.setPose(50, -15.0, 180);
//     intake();

//     // 49.7 47.2
//     chassis.moveToPoint(49.7, -46.2, 1000, {.forwards = true, .minSpeed=5}, false);
//     // 90
//     pros::delay(100);
//     chassis.turnToHeading(270, 1000, {.minSpeed = 5}, false);
//     matchLoaderActivate(true);
//     pros::delay(100);
    
//     // 60.4 45.2
//     chassis.moveToPoint(60.4, -46.2, 1000, {.forwards = true, .minSpeed=5}, false);
//     pros::delay(1000);

//     chassis.moveToPoint(49.7, -46.2, 1000, {.forwards = false, .minSpeed=5, .earlyExitRange=5}, false);
//     pros::delay(100);
//     matchLoaderActivate(false);

//     chassis.turnToHeading(90, 1000, {.minSpeed = 5}, false);
//     pros::delay(100);
//     chassis.moveToPoint(30, -47.2, 2000, {.forwards = true, .minSpeed=5, .earlyExitRange=5}, false);
//     outtake();
//     pros::delay(200);
//     intake();
//     pros::delay(1000);

//     // 49.1 46
//     chassis.moveToPoint(51.1, -46, 2000, {.forwards = false, .minSpeed=5, .earlyExitRange=5}, false);
//     pros::delay(100);
//     // theta -136
//     chassis.turnToHeading(35, 1000, {.minSpeed = 5}, false);
//     pros::delay(100);
//     // 11.6 9.9
//     chassis.moveToPoint(12, -12, 4000, {.forwards = true, .maxSpeed=80, .minSpeed=5, .earlyExitRange=5}, false);
//     outtake();

//     pros::delay(800);
//     intake();
//     // 18.4 12.8 180
//     chassis.moveToPoint(24, -24, 2000, {.forwards = false, .minSpeed=5, .earlyExitRange=5}, false);
//     pros::delay(100);
//     chassis.turnToHeading(350, 2000, {.minSpeed = 5}, false);
//     pros::delay(100);
//     holder.set_value(true);
//     chassis.moveToPoint(24, 24, 2000, {.forwards = true, .minSpeed=20, .earlyExitRange=5}, true);
//     pros::delay(500);
//     intakeStop();
//     chassis.turnToHeading(125, 2000, {.minSpeed = 20}, false);
//     pros::delay(100);
//     matchLoaderActivate(true);
//     chassis.moveToPoint(10, 10, 2000, {.forwards = true, .minSpeed=5}, false);
//     intake();
// }

// void leftPathRegionals() {
//     chassis.setPose(49.7, -15.0, 180);
//     intake();

//     // 49.7 47.2
//     chassis.moveToPoint(49.7, -47.0, 2000, {.forwards = true, .minSpeed=5}, false);
//     // 90
//     chassis.turnToHeading(270, 1000, {.minSpeed = 5}, false);
//     matchLoaderActivate(true);
//     pros::delay(50);

    
//     // 60.4 45.2
//     chassis.moveToPoint(62.4, -46.0, 900, {.forwards = true, .minSpeed=80}, false);
//     pros::delay(100);

//     chassis.moveToPoint(44.7, -46.0, 2000, {.forwards = false, .minSpeed=20, .earlyExitRange=5}, false);
//     pros::delay(100);
//     matchLoaderActivate(false);
//     // chassis.turnToHeading(180, 2000, {.minSpeed = 5}, false);
//     chassis.turnToHeading(90, 2000, {.minSpeed = 20, .earlyExitRange=5}, false);
//     pros::delay(100);
//     chassis.moveToPoint(30, -47, 1000, {.forwards = true, .minSpeed=20, .earlyExitRange=5}, false);
//     outtake();
//     pros::delay(100);
//     intake();
//     pros::delay(1200);

//     // // 49.1 46
//     // chassis.moveToPoint(46, -46, 2000, {.forwards = false, .minSpeed=5, .earlyExitRange=5}, false);
//     // blocker(false);
//     // pros::delay(100);
//     // // theta -136
//     // chassis.turnToHeading(405, 1000, {.minSpeed = 20}, false);
//     // pros::delay(100);

//     // chassis.moveToPoint(20, -20, 4000, {.forwards = true, .maxSpeed=80, .minSpeed=5, .earlyExitRange=5}, true);
//     // pros::delay(3000);
//     // intakeStop();
//     // // 11.6 9.9
//     // chassis.moveToPoint(9, -9, 1000, {.forwards = true, .maxSpeed=80, .minSpeed=5}, false);
//     // blocker(false);
//     // intake();
// }
