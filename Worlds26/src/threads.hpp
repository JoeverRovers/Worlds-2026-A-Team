#ifndef THREADS_HPP
#define THREADS_HPP

#include "pros/apix.h"
#include "PIDCore.hpp"
#include "FieldParams.hpp"
#include "globals.hpp"
extern int colour;
extern int localizeCounter;
extern int rejectedReadingCounter;
extern void amclTask();
extern void distanceSensorTask();
extern void distanceSensorTaskOld();
extern void distanceSensorTaskTemp();
extern void distanceSensorTask2();
extern void forceLocalize(sensorData currentSensor);
extern int counter;

#endif
