// Unit:      unsorted/tSecurityOfficerSystem.cpp
// Functions: 0x0043c96c to 0x0043ca94, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// First: tEntity.h declares tNetMsg as a class, and the first declaration names the symbol.
#include "Source/network/NetMsgClass.h"
#include "unsorted/tSecurityOfficerSystem.h"
#include "unsorted/tEntity.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tShipSystems.h"
#include "unsorted/tTransporterSystem.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tScrollText_Base.h"
#include "unsorted/fn_004a9803_Object.h"
#include "unsorted/fn_00510a85_object.h"

extern tEntityMgr g_008e1060;
extern tScrollText_Base* g_0096908c;
// HYPOTHESIS: data the scrolling text takes by address as its second argument; its type is not
// known, and tScrollText_Base declares that argument as a long.
extern const char g_0079b098[];

// FUNCTION: STARFLEETOP 0x0043c96c
tSecurityOfficerSystem::tSecurityOfficerSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag)
    : tOfficerSystem(pOwner, pGroup, pEntry, nFlag)
{
    field_d0 = 0;
    field_d4 = 0;
    field_d8 = false;
}

// The class adds nothing the destructor has to destroy (as tScienceOfficerSystem's).
// FUNCTION: STARFLEETOP 0x0043c9a4
// FUNCTION: STARFLEETOP 0x0043c9c0
tSecurityOfficerSystem::~tSecurityOfficerSystem()
{
}

// HYPOTHESIS: the symbol table gives this address no class. It sits among functions of
// tSecurityOfficerSystem, so it is placed here.
// FUNCTION: STARFLEETOP 0x0043ca04
bool tSecurityOfficerSystem::fn_0043ca04(int value)
{
    bool result = true;
    int& count = field_d0;
    if (count >= 8)
        result = false;
    else
        field_b0[count++] = value;
    return result;
}

// FUNCTION: STARFLEETOP 0x0043ca2b
bool tSecurityOfficerSystem::fn_0043ca2b(int value)
{
    bool found = false;
    for (int i = 0; i < field_d0; ++i)
    {
        if (field_b0[i] == value)
        {
            found = true;
            for (; i < field_d0 - 1; ++i)
                field_b0[i] = field_b0[i + 1];
            field_b0[--field_d0] = 0;
            i = field_d0;
        }
    }
    return found;
}

// HYPOTHESIS: the list holds the addresses of systems and weapons of the target ship; the raid
// orders 5, 13, 14 and 16 are the indexes of the systems they are compared with.
// FUNCTION: STARFLEETOP 0x0043ca94
void tSecurityOfficerSystem::vfunction39(float param_1)
{
    tRepairableShipSystem::vfunction39(param_1);
    tEntity* player = g_008e1060.mGetPlayersControledEntity();
    if (player)
    {
        tObject_0042496f* target = (tObject_0042496f*)g_008e1060.fn_0042496f(player->vfunction12());
        if (target != field_d4)
        {
            field_d0 = 0;
            field_d4 = target;
        }
        for (int i = 0; i < field_d0; ++i)
        {
            if (((tIndividualShipSystem*)field_b0[i])->vfunction56() == 0)
            {
                fn_0043ca2b(field_b0[i]);
                g_0096908c->vfunction6("HnRDestroy", (long)g_0079b098, 0.25f);
                if (vfunction35())
                    g_p0096d5d8->fn_00510a85(0x11);
            }
        }
    }

    if (!field_d8 && field_d4 && field_d0 > 0)
    {
        tObject_0042496f* ship = (tObject_0042496f*)g_008e1060.mGetPlayersControledEntity();
        if (ship)
        {
            fn_004a9803_Object* marines = (fn_004a9803_Object*)((tShipSystems*)ship->field_0xad4)->vfunction84();
            tTransporterSystem* transporter = (tTransporterSystem*)((tShipSystems*)ship->field_0xad4)->vfunction88();
            if (transporter)
            {
                transporter->field_80 = ((tEntity*)field_d4)->fID;
                if (transporter->dc_CanTransportToTarget() && marines->fn_004380e2(true) > 0)
                {
                    for (int i = 0; i < field_d0; ++i)
                    {
                        if (!transporter->dc_HasReadyTransporter())
                            break;
                        transporter->field_b0 = 3;
                        if (((tIndividualShipSystem*)field_b0[i])->vfunction14())
                        {
                            int weapon = ((tBaseWeapon*)field_b0[i])->field_f0;
                            transporter->field_b4 = true;
                            transporter->field_b8 = weapon;
                        }
                        else
                        {
                            int index;
                            if (field_b0[i] == ((tShipSystems*)field_d4->field_0xad4)->vfunction88())
                                index = 13;
                            else if (field_b0[i] == ((tShipSystems*)field_d4->field_0xad4)->vfunction76())
                                index = 14;
                            else if (field_b0[i] == ((tShipSystems*)field_d4->field_0xad4)->vfunction89())
                                index = 16;
                            else if (field_b0[i] == ((tShipSystems*)field_d4->field_0xad4)->vfunction85())
                                index = 5;
                            transporter->field_b4 = false;
                            transporter->field_b8 = index;
                        }
                        transporter->field_bc = 1;
                        transporter->fn_00456276();
                    }
                }
            }
        }
    }
}
