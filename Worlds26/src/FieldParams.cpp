#include "FieldParams.hpp"
#include <algorithm>
#include <vector>

//make sure to update both teamReds (main.cpp too)
bool teamRed2 = true;

// Define dynamic POLE_ERROR (default 4.0)
double POLE_ERROR = 4.0;

void setPoleError(double error) {
    POLE_ERROR = error;
}

// Define global variable
coord loc;

double mmToIn(double mm){return mm/25.4;} 

double mod360(double n) {
    double quotient = floor(n / 360);
    return n - quotient * 360;
}

double angleRad(double degrees) {
    return degrees * PI / 180;
}

double coordReading(double reading, double angle, double centerDist, double linearOffset) {
    double rad = angleRad(angle);
    double dist = centerDist + reading - linearOffset * tan(rad);
    double perpendicularDist = cos(rad) * dist;
    //double perpendicularDist = reading * cos(rad) + centerDist/cos(rad) + (linearOffset - centerDist*tan(rad))*sin(rad);
    return perpendicularDist;
}

int locCounter = 0;
coord sensorCoord(coord pos, double theta, sensorData sensor) {
    //distance reading of the sensor
    double reading = mmToIn(sensor.sensor.get());
    double deltaX = 0;
    double deltaY = 0;
    //the localized angle according to the sensor
    double realAngle = mod360(theta + sensor.angOffset);
    double distance;
    coord est; //estimated position

    if (realAngle < 15 || realAngle > 345) {
        //localize for when theta is within 350 and 10 degrees
        distance = coordReading(reading, realAngle, sensor.centerDist, sensor.linOffset);
        est.x = pos.x;
        est.y = FIELD_MAX_COORD - distance;
        deltaY = std::abs(pos.y - est.y);
    } else if (realAngle > 75 && realAngle < 105) {
        distance = coordReading(reading, realAngle - 90, sensor.centerDist, sensor.linOffset);
        est.x = FIELD_MAX_COORD - distance;
        est.y = pos.y;
        deltaX = std::abs(pos.x - est.x);
    } else if (realAngle > 165 && realAngle < 195) {
        //localize for when theta is between 170 and 190
        distance = coordReading(reading, realAngle - 180, sensor.centerDist, sensor.linOffset);
        est.x = pos.x;
        est.y = distance - FIELD_MAX_COORD;
        deltaY = std::abs(pos.y - est.y);
    } else if (realAngle > 255 && realAngle < 285) {
        distance = coordReading(reading, realAngle - 270, sensor.centerDist, sensor.linOffset);
        est.x = distance - FIELD_MAX_COORD;
        est.y = pos.y;
        deltaX = std::abs(pos.x - est.x);
    }
    //localize determination based on relevancy
    if (deltaX>POLE_ERROR || sensor.sensor.get_confidence()<60){
        est.x = pos.x;
    } 
    if (deltaY>POLE_ERROR || sensor.sensor.get_confidence()<60){
        est.y = pos.y;
    }
    return est;
}

double getCoord(lemlib::Pose pos, sensorData sensor, bool force) {
    double reading = mmToIn(sensor.sensor.get());
    double deltaX = 0;
    double deltaY = 0;
    double realAngle = mod360(pos.theta + sensor.angOffset);

    // Track if we actually hit one of the cardinal directions
    bool wallDetected = false; 

    double distance;
    // pros::lcd::print(3, "realAngle %f", realAngle);
    pros::lcd::print(3,"x, c: %d", locCounter);

    if (realAngle < 10 || realAngle > 350) {
        distance = coordReading(reading, realAngle, sensor.centerDist, sensor.linOffset);
        loc.x = pos.x;
        loc.y = 72.0 - distance; // Using 72 for 0,0 center
        deltaY = std::abs(pos.y - loc.y);
        wallDetected = true;
    } else if (realAngle > 80 && realAngle < 100) {
        distance = coordReading(reading, realAngle - 90, sensor.centerDist, sensor.linOffset);
        loc.x = 72.0 - distance;
        loc.y = pos.y;
        deltaX = std::abs(pos.x - loc.x);
        wallDetected = true;
    } else if (realAngle > 170 && realAngle < 190) {
        distance = coordReading(reading, realAngle - 180, sensor.centerDist, sensor.linOffset);
        loc.x = pos.x;
        loc.y = -72.0 + distance; 
        deltaY = std::abs(pos.y - loc.y);
        wallDetected = true;
    } else if (realAngle > 260 && realAngle < 280) {
        distance = coordReading(reading, realAngle - 270, sensor.centerDist, sensor.linOffset);
        loc.x = -72.0 + distance;
        loc.y = pos.y;
        deltaX = std::abs(pos.x - loc.x);
        wallDetected = true;
    }

    if (!wallDetected) {
        loc.y = pos.y;
        loc.x = pos.x;
        return 0;
    }
    if (!force) {
        if (deltaX > POLE_ERROR) {
            loc.x = pos.x;
            return 0;
        } 
        if (deltaY > POLE_ERROR) {
            loc.y = pos.y;
            return 0;
        }
    }
    ++locCounter;

    return deltaX > deltaY ? deltaX : deltaY;
}

double getCoordTemp(lemlib::Pose pos, sensorData sensor, bool teamRed){
    double reading = mmToIn(sensor.sensor.get());
    double deltaX = 0;
    double deltaY = 0;
    double realAngle = mod360(pos.theta + sensor.angOffset);
    double distance;
    pros::lcd::print(3, "realAngle %f", realAngle);
    if (realAngle < 10 || realAngle > 350) {
        distance = coordReading(reading, realAngle, sensor.centerDist, sensor.linOffset);
        loc.x = pos.x;
        loc.y = FIELD_MAX_COORD - distance;
        deltaY = std::abs(pos.y - loc.y);
    } else if (realAngle > 80 && realAngle < 100) {
        if (!teamRed){

        distance = coordReading(reading, realAngle - 90, sensor.centerDist, sensor.linOffset);
        loc.x = FIELD_MAX_COORD - distance;
        loc.y = pos.y;
        deltaX = std::abs(pos.x - loc.x);}
    } else if (realAngle > 170 && realAngle < 190) {
        distance = coordReading(reading, realAngle - 180, sensor.centerDist, sensor.linOffset);
        loc.x = pos.x;
        loc.y = distance - FIELD_MAX_COORD;
        deltaY = std::abs(pos.y - loc.y);
    } else if (realAngle > 260 && realAngle < 280) {
        if(teamRed){
        distance = coordReading(reading, realAngle - 270, sensor.centerDist, sensor.linOffset);
        loc.x = distance - FIELD_MAX_COORD;
        loc.y = pos.y;
        deltaX = std::abs(pos.x - loc.x);}
    }
    if (deltaX>POLE_ERROR){
        loc.x = pos.x;
        return 0;
    } 
    if (deltaY>POLE_ERROR){
        loc.y = pos.y;
        return 0;
    }
    return deltaX > deltaY? deltaX:deltaY;
}

//AMCL



double calcDist(double x, double y, double robotTheta, double angleRelative) {
    double distSensorAngleRelative;
    double dx;
    double dy;
    double distance;
    double distSensorAngle = robotTheta - angleRelative;
    double twoPi = 2 * PI; // tuff
    distSensorAngle = fmod(distSensorAngle, twoPi);
    if (distSensorAngle < 0) {
        distSensorAngle += twoPi;
    }
    if ((0 <= distSensorAngle && distSensorAngle < PI / 4) || (7 * PI / 4 <= distSensorAngle && distSensorAngle < 2 * PI)) {
        distSensorAngleRelative = distSensorAngle;
        dx = FIELD_MAX_COORD - x;
        dy = tan(distSensorAngleRelative) * dx;
        distance = sqrt(pow(dx, 2) + pow(dy, 2));
    }
    else if ((PI / 4) <= distSensorAngle && (distSensorAngle < 3 * PI / 4)) {
        distSensorAngleRelative = distSensorAngle - PI / 2;
        dy = FIELD_MAX_COORD - y;
        dx = tan(distSensorAngleRelative) * dy;
        distance = sqrt(pow(dx, 2) + pow(dy, 2));
    }
    else if ((3*PI/4 <= distSensorAngle) && (distSensorAngle < 5*PI/4)) {

        distSensorAngleRelative = distSensorAngle - PI;
        dx = -FIELD_MAX_COORD - x;
        dy = tan(distSensorAngleRelative) * dx;
        distance = sqrt(pow(dx, 2) + pow(dy, 2));
    }
    else {
        distSensorAngleRelative = distSensorAngle - 3 * PI / 2;
        dy = -FIELD_MAX_COORD - y;
        dx = tan(distSensorAngleRelative) * dy;
        distance = sqrt(pow(dx, 2) + pow(dy, 2));
    }
    return distance;
}

double computeWeight(double predicted, double measured, double stdev) {
    double error = measured - predicted;
    double exponent = - (pow(error, 2)) / (2.0 * pow(stdev, 2));
    return exp(exponent);
}

double calculateDistWeight(Point point, double stdev, sensorData sensor, lemlib::Pose pos){
    constexpr double kDegToRad = PI / 180.0;
    const double angleRelative = sensor.angOffset * kDegToRad;
    const double poseTheta = pos.theta * kDegToRad;
    coord curr;
    curr.x = pos.x;
    curr.y = pos.y;
    coord calcPoint = sensorCoord(curr, pos.theta, sensor);
    double trueDistance = calcDist(calcPoint.x, calcPoint.y, poseTheta, angleRelative);
    double pointDistance = calcDist(point.x, point.y, point.theta, angleRelative);
    double x_comp = trueDistance * cos(poseTheta - angleRelative);
    double y_comp = trueDistance * sin(poseTheta - angleRelative);
    double point_x = pointDistance * cos(point.theta - angleRelative);
    double point_y = pointDistance * sin(point.theta - angleRelative);
    double weight_x = computeWeight(point_x, x_comp, stdev);
    double weight_y = computeWeight(point_y, y_comp, stdev);
    double weight_theta = computeWeight(point.theta - angleRelative, poseTheta - angleRelative, stdev/20.0);


    return weight_x * weight_y * weight_theta;
}
double stdev = 2; 
Point points[500]; // declare #points
double maxWeight = 0;
double averageWeight = 0;

void generateRandomPoints(int count, bool randomWeighting = true, double targetX = 0, double targetY = 0, double targetTheta = 0) {
    std::random_device rd;
    std::mt19937 gen(rd());  // RNG engine per scope
    std::uniform_real_distribution<double> dist01(0.0, 1.0);
    double totalWeight = 1;

    const int particleCount = std::min(count, static_cast<int>(std::size(points)));
    for (int i = 0; i < particleCount; i++) {
        double x = -72 + 144 * dist01(gen);
        double y = -72 + 144 * dist01(gen);
        double theta = 2 * PI * dist01(gen);
        double weight;
        weight = 1.0 / particleCount;
        points[i] = Point(x, y, theta, weight);
    }
    if (!randomWeighting) {
        double totWeight = 0;
        for (int i = 0; i < particleCount; i++) {
            Point& point = points[i];
            double distance = std::max(pow(point.x-targetX,2) + pow(point.y-targetY,2), 0.01);
            totWeight += 1/distance;
        }
        for (int i = 0; i < particleCount; i++) {
            Point point = points[i];
            double distance = std::max(pow(point.x-targetX,2) + pow(point.y-targetY,2), 0.01);
            double absoluteWeight = 1/distance;
            point.setWeight(absoluteWeight*100/totWeight);
            point.setPoint(point.x, point.y, PI*targetTheta/180);
            points[i] = point;
        }
    }

}
double calculateWeighting(Point point,std::span <sensorData> sensData, lemlib::Pose pos){
        double totalWeight = 1;
        int size = std::size(sensData);
        for(int i = 0; i < size; i++){
            totalWeight *= calculateDistWeight(point, stdev, sensData[i], pos);
//            System.out.println("Total weight: " + totalWeight);
        }
        return totalWeight;
    }

void determineWeighting(std::span<sensorData> sensData, lemlib::Pose pos){
        for(size_t i = 0; i < std::size(points); i++){
            double calculatedWeight = calculateWeighting(points[i], sensData, pos);
            points[i].setWeight(calculatedWeight);
//            System.out.println("weight: " + calculatedWeight);
        }

    }

void normalizeWeights(std::span <Point> pointSpan){
    const size_t count = pointSpan.size();
    if (count == 0) return;
    double totalWeight = 0;
    for(size_t i = 0; i < count; i++){
        totalWeight += pointSpan[i].weight;
    }
    averageWeight = totalWeight / count;

    double currMax = 0.0;
    if(totalWeight > 0){
        for(size_t i = 0; i < count; i++){
            double weight = pointSpan[i].weight / totalWeight;
            currMax = std::max(currMax, weight);
            pointSpan[i].setWeight(weight);
        }
    }
    else{
        double uniformWeight = 1.0 / count;
        currMax = uniformWeight;
        for(size_t i = 0; i < count; i++){
            pointSpan[i].setWeight(uniformWeight);
        }
    }
    maxWeight = currMax;

}

void conductResampling(){
    Point temp[sizeof(points)/sizeof(points[0])];
    for(int i = 0; i < sizeof(points) / sizeof(points[0]); i++){
        //create new point objects
        temp[i] = Point(generateCumulativePoint(points), true, sizeof(points)/sizeof(points[0]));
    }
    for(int i = 0; i < 500; i++)
        points[i] = temp[i];
}

Point generateCumulativePoint(std::span <Point> points){
    std::random_device rd;
    std::mt19937 gen(rd());  // RNG engine per scope
    std::uniform_real_distribution<double> dist01(0.0, 1.0);
    const size_t count = points.size();
    if (count == 0) return Point();
    std::vector<double> weightArr(count);
    weightArr[0] = points[0].weight;
    for(size_t i = 1; i < count; i++){
        weightArr[i] = weightArr[i - 1] + points[i].weight;
    }
//        System.out.println(Arrays.toString(weightArr));

    double randomWeight = dist01(gen) * weightArr.back();

    auto it1 = std::lower_bound(weightArr.begin(), weightArr.end(), randomWeight);
    size_t index = std::distance(weightArr.begin(), it1);
    if (index >= count) index = count - 1;
    return points[index];
}

void updatePoints(double dx, double dy, double dTheta){
    for(int i = 0; i < sizeof(points) / sizeof(points[0]); i++){
        points[i].updatePoint(dx, dy, dTheta);
    }
}



lemlib::Pose updateIteration(lemlib::Pose pos, double dx, double dy, double dTheta) {
    updatePoints(dx, dy, dTheta * PI / 180.0);
    // `pos` is already the latest odom pose in callers, so return it directly.
    return pos;

}
void runIteration(lemlib::Pose pos, std::span<sensorData> sens, double dx, double dy, double dTheta) {
    lemlib::Pose predictedPose = updateIteration(pos, dx, dy, dTheta);
    determineWeighting(sens, predictedPose);
    normalizeWeights(points);
//        System.out.printf("Top weight: %.5f, Avg weight: %.5f\n", getMaxWeight(), getAverageWeight());
    conductResampling();
}
Point estimateConvergencerobotics() {
    double sumX = 0, sumY = 0;
    double sumSin = 0, sumCos = 0;

    for (Point p : points) {
        sumX += p.x * p.weight;
        sumY += p.y * p.weight;
        sumSin += sin(p.theta) * p.weight;
        sumCos += cos(p.theta) * p.weight;
    }

    double meanX = sumX;
    double meanY = sumY;
    double meanTheta = atan2(sumSin, sumCos);
    double twoPi = 2 * PI;
    meanTheta = fmod(meanTheta, twoPi);
    if(meanTheta < 0){
        meanTheta += twoPi;
    }

    return Point(meanX, meanY, meanTheta, 1.0);
}
