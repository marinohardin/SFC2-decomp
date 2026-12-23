// Unit: unsorted/tSpecialSensorSystem.cpp (original file unknown).

#include "unsorted/tIndividualShipSystem.h"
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
