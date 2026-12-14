// Unit: unsorted/tSpecialSensorSystem.cpp (original file unknown).

#include "unsorted/tIndividualShipSystem.h"

// HYPOTHESIS: the direct base is tRepairableShipSystem (the override calls its slot 38).
class tSpecialSensorSystem : public tRepairableShipSystem
{
public:
    virtual void vfunction39(float param_1);
};

// FUNCTION: STARFLEETOP 0x0043dabd
void tSpecialSensorSystem::vfunction39(float param_1)
{
    tRepairableShipSystem::vfunction39(param_1);
}
