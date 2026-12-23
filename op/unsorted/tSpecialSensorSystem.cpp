// Unit: unsorted/tSpecialSensorSystem.cpp (original file unknown).

#include "unsorted/tSubSensor.h"
int fn_00453c60(const char* param_1, int param_2, int param_3);
// HYPOTHESIS: the direct base is tRepairableShipSystem (the override calls its slot 38).
class tSpecialSensorSystem : public tRepairableShipSystem
{
public:
    tSpecialSensorSystem(int param_1, int param_2, int* param_3, int param_4);
    virtual void vfunction39(float param_1);
};

// FUNCTION: STARFLEETOP 0x0043dabd
void tSpecialSensorSystem::vfunction39(float param_1)
{
    tRepairableShipSystem::vfunction39(param_1);
}

// The name is from RTTI (vftable 0x0079c2d4).
class tScannerSystem : public tSubSensor
{
public:
    tScannerSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);
};

// HYPOTHESIS: the parameter types follow tSensorSystem's constructor (0x0043da0f).
// FUNCTION: STARFLEETOP 0x0043dacd
tScannerSystem::tScannerSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    field_2c = param_1;
    field_0c = 0x5b;
    field_1c = 0x14;
    field_78 = 0x32;
    vfunction94(field_80, -1);
    // Both adjustments dispatch through the ship system's vftable.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_18 = fn_00453c60("Scanners", 0, 0);
    // HYPOTHESIS: 0x0043d9c7 is a member of this class, still named for a stand-in.
    ((fn_0043d9c7_Object*)this)->fn_0043d9c7(field_14 >> 7);
}

// FUNCTION: STARFLEETOP 0x0043db7b
// HYPOTHESIS: four parameters (ret 0x10), as in the other system constructors.
tSpecialSensorSystem::tSpecialSensorSystem(int param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    // HYPOTHESIS: param_1 is the owning ship.
    field_2c = (fn_owner_type*)param_1;
    field_0c = 0x5c;
    field_1c = 0x14;
    field_78 = 10;
    vfunction94(10, -1);
    // HYPOTHESIS: dispatched through the vftable in the original, so not called on the
    // constructed object's static type.
    tIndividualShipSystem* system = this;
    system->vfunction49(param_3[2] - field_14);
    system->vfunction47(param_3[1] - field_10);
    field_18 = fn_00453c60("SpecialSensors", 20900, 0);
}
