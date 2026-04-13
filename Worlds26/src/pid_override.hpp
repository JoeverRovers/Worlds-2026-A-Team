#pragma once

namespace pid_override {

float fuzzyScaleP(float error, float derivative);
float fuzzyScaleI(float error);
float fuzzyScaleD(float derivative);

}
