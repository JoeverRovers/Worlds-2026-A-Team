#ifndef FIELDPARAMS_H
#define FIELDPARAMS_H

#include <cmath>
#include <iostream>
#include "lemlib/api.hpp"
#include "lemlib/asset.hpp"
#include "main.h"
#include <random>


#define PI 3.1415926525897932
#define FIELD_MAX_COORD 72 //distance in inches from the edge of the field to the center
#define FIELD_WIDTH 144
// POLE_ERROR is now a dynamic variable, initialized to default 4
extern double POLE_ERROR; 
// Function to update POLE_ERROR dynamically from paths/auton
void setPoleError(double error);
#define UPDATE_DEVIATION 0.25 //the amount that the measured must be different from the stored value for an update to occur

struct coord {
    double x;
    double y;
};  

struct sensorData {
    pros::Distance sensor;
    double centerDist;
    double linOffset;
    double angOffset;
};

extern coord loc; // Declare loc as external

double mmToIn(double mm);
double mod360(double n);
double angleRad(double degrees);
double coordReading(double reading, double angle, double centerDist, double linearOffset);
double getCoord(lemlib::Pose pos, sensorData sensor, bool force = false);
double getCoordTemp(lemlib::Pose pos, sensorData sensor, bool teamRed);
coord sensorCoord(coord pos, double theta, sensorData sensor);
class Point {
    public:
    double x;
    double y;
    double theta;   
    double weight;

    Point() = default;
    Point(double x, double y, double theta)
        : x(x), y(y), theta(theta)
    {}


    Point(double x, double y, double theta, double weight)
        : x(x), y(y), theta(theta), weight(weight)
    {} 

    Point(Point p, bool addNoise, int numPoints){
        if (addNoise) {
            this->x = p.x + nextGaussian() * 2;
            this->y = p.y + nextGaussian() * 2;
            this->theta = p.theta + nextGaussian() * 0.1;
            this->weight = 1.0 / numPoints;
        }   
        else {
            this->x = p.x;
            this->y = p.y;
            this->theta = p.theta;
        }
    }
    Point(Point p, bool addNoise, unsigned int numPoints){
        if (addNoise) {
            this->x = p.x + nextGaussian() * 2;
            this->y = p.y + nextGaussian() * 2;
            this->theta = p.theta + nextGaussian() * 0.1;
            this->weight = 1.0 / numPoints;
        }   
        else {
            this->x = p.x;
            this->y = p.y;
            this->theta = p.theta;
        }
    }

    double nextGaussian() {
        double mean = 0;
        double stddev = 1;
        // Static objects to maintain state across calls
        static std::random_device rd{}; // Provides a non-deterministic seed
        static std::mt19937 gen{rd()}; // Mersenne Twister engine, seeded once
        
        // Normal distribution object, parameterized with mean and standard deviation
        std::normal_distribution<double> d(mean, stddev); 
        
        // Generate and return a random number from the distribution
        return d(gen); 
    }

    

    void setWeight(double weight) {
        this->weight = weight;
    }

    void setPoint(double x, double y, double theta) {
        this->x = x;
        this->y = y;
        this->theta = theta;
    }

    void updatePoint(double dx, double dy, double dTheta) {
        x += dx;
        y += dy;
        theta = fmod(theta + dTheta, 2 * PI);
        if (theta < 0) theta += 2 * PI;
        if(x < -FIELD_MAX_COORD){
            x = -FIELD_MAX_COORD;
        }
        if(x > FIELD_MAX_COORD){
            x = FIELD_MAX_COORD;
        }
        if(y < -FIELD_MAX_COORD){
            y = -FIELD_MAX_COORD;
        }
        if(y > FIELD_MAX_COORD){
            y = FIELD_MAX_COORD;
        }
    }
};
void generateRandomPoints(int count, bool randomWeighting , double targetX , double targetY, double targetTheta);
double calculateWeighting(Point point, std::span<sensorData> sensData, lemlib::Pose pos);
void determineWeighting(std::span<sensorData> sensData, lemlib::Pose pos);
void normalizeWeights(std::span<Point> points);
void conductResampling();
Point generateCumulativePoint(std::span<Point> points);
void updatePoints(double dx, double dy, double dTheta);
lemlib::Pose updateIteration(lemlib::Pose pos, double dx, double dy, double dTheta);
void runIteration(lemlib::Pose pos, std::span<sensorData> sens, double dx, double dy, double dTheta);
Point estimateConvergencerobotics() ;

#endif
