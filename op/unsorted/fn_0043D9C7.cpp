// Functions: 0x0043d9c7 to 0x0043da0f, original file unknown.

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

// FUNCTION: STARFLEETOP 0x0043d9c7
void fn_0043d9c7_Object::fn_0043d9c7(int param_1)
{
    if (param_1 < 4)
        field_80 = 3;
    else if (param_1 <= 6)
        field_80 = 2;
    else if (param_1 <= 10)
        field_80 = 1;
    else
        field_80 = 0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043da08_owner
{
public:
	int body_0043da08();

	char	pad00[0x80];
	int	m_80;
};

inline int fn_0043da08_owner::body_0043da08()
{
	return m_80;
}

#include "unsorted/fn_0043e366_part.h"

// FUNCTION: STARFLEETOP 0x0043da08
int fn_0043e366_part::fn_0043da08()
{
	return ((fn_0043da08_owner *)this)->body_0043da08();
}

#include "unsorted/tIndividualShipSystem.h"

// The name is from RTTI (vftable 0x0079c144).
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

class tSensorSystem : public tSubSensor
{
public:
	tSensorSystem(fn_owner_type *param_1, int param_2, int *param_3, int param_4);
};

// HYPOTHESIS: the parameter types follow tHullSystem's constructor; param_4 is not read.
// FUNCTION: STARFLEETOP 0x0043da0f
tSensorSystem::tSensorSystem(fn_owner_type *param_1, int param_2, int *param_3, int param_4)
{
	field_28 = param_2;
	field_2c = param_1;
	field_0c = 0x5a;
	field_1c = 0x14;
	field_78 = 0x32;
	vfunction94(field_80, -1);
	// Both adjustments dispatch through the ship system's vftable.
	tIndividualShipSystem *system = this;
	system->vfunction49(param_3[2] - field_14);
	system->vfunction47(param_3[1] - field_10);
	field_18 = fn_00453c60("Sensors", 0, 0);
	// HYPOTHESIS: 0x0043d9c7 is a member of this class, still named for a stand-in.
	((fn_0043d9c7_Object *)this)->fn_0043d9c7(field_14 >> 7);
}
