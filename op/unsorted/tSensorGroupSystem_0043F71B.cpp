// Unit:      unsorted/tSensorGroupSystem_0043F71B.cpp
// Functions: 0x0043f71b to 0x0043f71b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tSensorGroupSystem.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tEntityShip.h"
#include "Source/entity/entity_physical.h"

extern tEntityMgr g_008e1060;

int fn_0043ecde(float param_1);

// HYPOTHESIS: the effect of ECM on a shot from the owner at the entity with the ID param_2: the
// target's ECM, what lies between the two and the level of the helm officer's manoeuvre, less the
// owner's ECCM. param_1 is the ship systems object that tShipSystemsFighter_00445039.cpp passes as an int.
// FUNCTION: STARFLEETOP 0x0043f71b
int tSensorGroupSystem::fn_0043f71b(int param_1, int param_2)
{
    float eccm = 0.0f;
    float ecm = 0.0f;
    float terrain = 0.0f;
    float maneuver = 0.0f;
    vfunction33_result* owner = field_2c->vfunction108();
    tObject_0042496f* target = (tObject_0042496f*)g_008e1060.fn_004249c0(g_008e1060.mFindID(param_2));
    if (owner != 0)
    {
        tSensorGroupSystem* sensors = (tSensorGroupSystem*)((tShipSystems*)param_1)->vfunction85();
        if (!((tEntityShip*)owner)->fn_00419c87() && sensors != 0)
            eccm = sensors->fn_0043e776() + sensors->fn_0043e761();
        else if (((tObject_0042496f*)owner)->field_0x870 == 0x16)
            eccm = 2.0f;
        else
            eccm = 0.0f;
    }
    if (target != 0)
    {
        tSensorGroupSystem* sensors = (tSensorGroupSystem*)((tShipSystems*)target->field_0xad4)->vfunction85();
        ((tShipSystems*)target->field_0xad4)->vfunction80();
        if (!((tEntityShip*)target)->fn_00419c87() && sensors != 0)
        {
            ecm = sensors->fn_0043e76f() + sensors->fn_0043e75a();
            if (((tPhysicalEntity*)target)->vfunction59() != -1)
                ecm += 6.0f;
            // The original does not use the sum.
            float unused = sensors->fn_0043e776() + sensors->fn_0043e761();
            terrain = (float)fn_0043f023(owner, target);
        }
        else
        {
            if (target->field_0x870 == 0x16)
                ecm = 2.0f;
            else
                ecm = 0.0f;
            terrain = (float)fn_0043f023(owner, target);
        }
        tOfficerSystem* helm = (tOfficerSystem*)((tShipSystems*)param_1)->vfunction79();
        fn_owner_slot79_result* other = (fn_owner_slot79_result*)((tShipSystems*)param_1)->vfunction80();
        if (helm != 0 && other != 0 && other->fn_0043c019())
        {
            switch (helm->vfunction101())
            {
            case 1:
                maneuver = 6.0f;
                break;
            case 2:
                maneuver = 5.0f;
                break;
            case 3:
                maneuver = 4.0f;
                break;
            case 4:
                maneuver = 3.0f;
                break;
            case 5:
                maneuver = 1.0f;
                break;
            }
        }
    }
    float total = maneuver + terrain + ecm - eccm;
    if (total < 0.0f)
        total = 0.0f;
    return fn_0043ecde(total);
}
