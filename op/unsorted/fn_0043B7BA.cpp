// Unit:      unsorted/fn_0043B7BA.cpp
// Profile:   game-release (harness/units.json)

// First: tEntity.h declares tNetMsg as a class, and the first declaration names the symbol.
#include "Source/network/NetMsgClass.h"
#include "unsorted/tEngineeringOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityShip.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tNetMsg_kEnableShipModeChange.h"
#include "unsorted/fn_0043d96b_owner.h"
#include "unsorted/tEngineGroupSystem.h"

// FUNCTION: STARFLEETOP 0x0043b7ba
void tEngineeringOfficerSystem::fn_0043b7ba()
{
    tEngineGroupSystem *engines = ((tObject_00416d41_ad4 *)field_2c)->vfunction89();
    if (engines)
        engines->fn_00439718();
}

// FUNCTION: STARFLEETOP 0x0043b7d1
void tEngineeringOfficerSystem::fn_0043b7d1()
{
    tEngineGroupSystem *engines = ((tObject_00416d41_ad4 *)field_2c)->vfunction89();
    if (engines)
        engines->fn_00439779();
}

// HYPOTHESIS: an engineering officer's member like the two above; no caller is known. The byte
// at +0x78 of the engine group is the one 0x0043b7fe reads.
// FUNCTION: STARFLEETOP 0x0043b7e8
char tEngineeringOfficerSystem::fn_0043b7e8()
{
    char *engines = (char *)((tObject_00416d41_ad4 *)field_2c)->vfunction89();
    if (engines)
        return engines[0x78];
    return 0;
}

// HYPOTHESIS: an engineering officer's member under the class its callers use; the symbol
// table's name, a destructor of the message, does not fit a function that stores no vftable
// in this.
// FUNCTION: STARFLEETOP 0x0043b7fe
void tObject_0043b7fe::fn_0043b7fe()
{
    tEngineeringOfficerSystem *officer = (tEngineeringOfficerSystem *)this;
    char *mode = (char *)((tShipSystems *)officer->field_2c)->vfunction90();
    tEntityShip *ship = (tEntityShip *)officer->vfunction33();
    if (officer->field_11c && mode && ship)
    {
        tNetMsg_kEnableShipModeChange msg;
        msg.field_4 = 8;
        msg.field_8 = !mode[0x78];
        gNetControl.mQueueMsg(&msg, 0x10, ship->fID, 500.0);
    }
}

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

// Takes a system out of the repair queue; the repair under way stops when it is the first one.
// FUNCTION: STARFLEETOP 0x0043b8c3
bool tEngineeringOfficerSystem::fn_0043b8c3(tIndividualShipSystem *system)
{
    bool removed = false;
    for (int i = 0; i < field_118; i++)
    {
        if (field_100[i] == (tRepairableShipSystem *)system)
        {
            if (i == 0)
            {
                tMinMaxFloat *level = &field_d8;
                level->vfunction3(0.0f);
                field_fc = 0.0f;
                ((fn_0043d96b_owner *)system)->fn_0043d96b();
            }
            removed = true;
            for (; i < field_118 - 1; i++)
                field_100[i] = field_100[i + 1];
            field_118--;
            field_100[field_118] = 0;
            i = field_118;
        }
    }
    return removed;
}
