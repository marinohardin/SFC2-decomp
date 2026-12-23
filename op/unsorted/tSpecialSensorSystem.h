//	tSpecialSensorSystem.h: tSpecialSensorSystem and tScannerSystem, two of a ship's sensor
//	systems.
// Evidence:  class (RTTI; original file unknown)

#ifndef tSpecialSensorSystem_h
#define tSpecialSensorSystem_h 1

#include "unsorted/tSubSensor.h"

// HYPOTHESIS: the direct base is tRepairableShipSystem (the override calls its slot 38).
class tSpecialSensorSystem : public tRepairableShipSystem
{
public:
    tSpecialSensorSystem(int param_1, int param_2, int* param_3, int param_4);
    virtual void vfunction39(float param_1);
};

// The name is from RTTI (vftable 0x0079c2d4).
class tScannerSystem : public tSubSensor
{
public:
    tScannerSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);
};

#endif	// tSpecialSensorSystem_h
