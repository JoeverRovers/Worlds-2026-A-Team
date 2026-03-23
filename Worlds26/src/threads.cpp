#include "threads.hpp"
#include "FieldParams.hpp"
#include <cmath>

bool teamRed;

int localizeCounter = 0;
int rejectedReadingCounter = 0;

void amclTask() {
    
    static pros::Task amcl([]{
        lemlib::Pose last_pose = chassis.getPose();
        generateRandomPoints(500,false, last_pose.x, last_pose.y, last_pose.theta);
        while (true) {
            pros::delay(100);
            lemlib::Pose pose = chassis.getPose();
            lemlib::Pose deltaPose = pose - last_pose;
            double deltaTheta = pose.theta - last_pose.theta;
            while (deltaTheta > 180) deltaTheta -= 360;
            while (deltaTheta < -180) deltaTheta += 360;
            runIteration(pose, sensData, deltaPose.x, deltaPose.y, deltaTheta);
            Point estimate = estimateConvergencerobotics();
            chassis.setPose(estimate.x, estimate.y, estimate.theta/PI*180);
            last_pose = pose;
            
        }
        
    });
}
// Sense Distance
bool senseDistance() {
    double delta;
    lemlib::Pose pos = chassis.getPose();

    for (sensorData& currentSensor : sensData) {
        const double delta = getCoord(pos, currentSensor);
        if (delta <= UPDATE_DEVIATION) {
            ++rejectedReadingCounter;
            continue;
        }
        ++localizeCounter;
        chassis.setPose(loc.x, loc.y, pos.theta);
        return true;
    }

    return false;
}
void forceLocalize(sensorData sensor) {
    lemlib::Pose pos = chassis.getPose();
    const double delta = getCoord(pos, sensor, true);
    if (delta > UPDATE_DEVIATION) {
        ++localizeCounter;
        chassis.setPose(loc.x, loc.y, pos.theta);
    } else {
        ++rejectedReadingCounter;
    }
}
void distanceSensorTask() {
    static pros::Task distanceTask([]() {
        int counter = 0;
        while (true) {
            // if (counter > 10) {
            //     bool worked = senseDistance();
            //     if (worked) {
            //         counter = 0;
            //     }
            // }
            // else {
            //     ++counter;
            // }
            senseDistance();
            pros::delay(100);
        }
    }, "distanceTask");
}

void distanceSensorTask2() {
    pros::Task distanceTask([]() {
        double currentX = chassis.getPose().x;
        double currentY = chassis.getPose().y;
        while (true) {
            if ((std::abs(chassis.getPose().x - currentX) + std::abs(chassis.getPose().y - currentY)) < 3){
                senseDistance();
            }
            currentX = chassis.getPose().x;
            currentY = chassis.getPose().y;
            pros::delay(50);
        }
    });
}

void distanceSensorTaskTemp() {
    pros::Task distanceTask([]() {
        while (true) {
            double delta;
            master.print(0,0,"Output: %f", chassis.getPose().y);

            // master.print(0,0,"localize: %d", localizeCounter);
            for (sensorData currentSensor : sensData){
                lemlib::Pose pos = chassis.getPose();
                if (currentSensor.sensor.get_confidence()>20) {
                    delta = getCoordTemp(pos, currentSensor, teamRed);
                    if (delta > UPDATE_DEVIATION){
                        ++localizeCounter;
                        chassis.setPose(loc.x, loc.y,pos.theta);
                    }
                }
                // pros::delay(20);
            }
            pros::delay(50);
        }
    });
}
