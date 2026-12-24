// Unit:      unsorted/fn_0043B7BA.cpp
// Profile:   game-release (harness/units.json)

#include "unsorted/tEngineeringOfficerSystem.h"

// Queues a system for repair, unless it is queued already or the queue is full.
// FUNCTION: STARFLEETOP 0x0043b86a
bool tEngineeringOfficerSystem::fn_0043b86a(tIndividualShipSystem *system)
{
    bool add = true;
    vfunction33();
    if (field_118 >= 6 || field_118 > field_b0)
        add = false;
    for (int i = 0; i < field_118; i++)
    {
        if (field_100[i] == (tRepairableShipSystem *)system)
            add = false;
    }
    if (add)
        field_100[field_118++] = (tRepairableShipSystem *)system;
    return add;
}
