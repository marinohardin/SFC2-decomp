#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include "unsorted/tShieldSystem.h"
#include "unsorted/tShieldGroup.h"

// HYPOTHESIS: a global tMatrix at 0x0090b280; its name is not known.
// FUNCTION: STARFLEETOP 0x0043f923
// FUNCTION: STARFLEETOP 0x0043f934
tMatrix g_0090b280;

// FUNCTION: STARFLEETOP 0x0043f946
tShieldSystem::tShieldSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag)
{
    field_80 = false;
    field_45 = false;
    field_82 = false;
    field_88 = false;
    field_28 = (int)pGroup;
    field_84 = 0.0f;
    field_81 = true;
    field_8c = 0.0f;
    field_2c = pOwner;
    // HYPOTHESIS: tShipSystemEntry is defined only in tShieldGroup.cpp, so its dwords are read
    // by index here: +0xc the system's type, +0x8 and +0x4 two levels.
    const int* entry = (const int*)pEntry;
    field_0c = entry[3];
    // HYPOTHESIS: dispatched through the vftable, as in tCloakSystem's constructor.
    tIndividualShipSystem* system = this;
    system->vfunction49(entry[2] - field_14);
    system->vfunction47(entry[1] - field_10);
    // HYPOTHESIS: one body per shield facing, as in tShieldGroup's slot 108; the compiler merges
    // the six, and their count decides that the constant 1 is the one kept in a register.
    switch (field_0c)
    {
    case 0x37:
        field_1c = 0x3c;
        field_78 = 1;
        vfunction94(1, -1);
        break;
    case 0x38:
        field_1c = 0x3c;
        field_78 = 1;
        vfunction94(1, -1);
        break;
    case 0x39:
        field_1c = 0x3c;
        field_78 = 1;
        vfunction94(1, -1);
        break;
    case 0x3a:
        field_1c = 0x3c;
        field_78 = 1;
        vfunction94(1, -1);
        break;
    case 0x3b:
        field_1c = 0x3c;
        field_78 = 1;
        vfunction94(1, -1);
        break;
    case 0x3c:
        field_1c = 0x3c;
        field_78 = 1;
        vfunction94(1, -1);
        break;
    }
    field_18 = fn_00453c60("Shields", 2500, 0);
}

// FUNCTION: STARFLEETOP 0x0043fa24
bool tShieldSystem::vfunction108()
{
    return field_81;
}

// FUNCTION: STARFLEETOP 0x0043fa2b
bool tShieldSystem::vfunction109()
{
    // HYPOTHESIS: field_28 holds the owning tShieldGroup.
    tShieldGroup* group = (tShieldGroup*)field_28;
    if (group && group->vfunction64())
        return field_45;
    return false;
}
