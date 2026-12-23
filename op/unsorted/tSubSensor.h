//	tSubSensor.h: tSubSensor, the base of the sensor and scanner systems.
// Evidence:  class (RTTI type descriptor 0x008403f0; original file unknown)

#ifndef tSubSensor_h
#define tSubSensor_h 1

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: the owning class is not identified. It writes a 32-bit member at +0x80, which is
// where tSubSensor (below) keeps its level; only the offset is recovered here, so the class
// stands in.
class fn_0043d9c7_Object
{
public:
    void fn_0043d9c7(int param_1);

    char pad0[0x80];
    int field_80;
};

// HYPOTHESIS: tSubSensor (RTTI type descriptor 0x008403f0, next to tSensorSystem's) is the
// base between tRepairableShipSystem and tSensorSystem and holds the level 0x0043d9c7 sets,
// 0 to 3. Its inline constructor stores the level before the constructor's state changes, as
// the original does; a member of tSensorSystem or a second base does not.
class tSubSensor : public tRepairableShipSystem
{
public:
	tSubSensor() : field_80(3) {}

	int	field_80;
};

#endif	// tSubSensor_h
