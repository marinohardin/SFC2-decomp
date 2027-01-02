//	tOfficerSystem.cpp: tOfficerSystem's members.
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)

#define tvectormath_destructor
#define TOBJECT_0092DEB4_VFUNCTION94_LONG
#include "Tiger/tvectormath.h"
#include "unsorted/tOfficerSystem.h"
#include "Tiger/tgStrMgr.h"
#include "unsorted/tObject_0092deb4.h"

void fn_0040ec85(int size, void* value, tSFCStream& buf, unsigned char flags, char* name);

// The race names, by race index.
extern char* g_0083e2ec[];
// HYPOTHESIS: name suffixes, by officer post; joined to the race's name, one gives the string
// group an officer's name is drawn from.
extern char* g_00840030[];
extern tStrMgrCore g_008f5118;

// HYPOTHESIS: a global tMatrix at 0x0090b1a0; its name is not known.
// FUNCTION: STARFLEETOP 0x0043a290
// FUNCTION: STARFLEETOP 0x0043a2a1
tMatrix g_0090b1a0;

// HYPOTHESIS: the local names.
// FUNCTION: STARFLEETOP 0x0043a2b3
tOfficerSystem::tOfficerSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag)
{
    field_28 = (int)pGroup;
    field_2c = pOwner;
    // HYPOTHESIS: dispatched through the vftable, as in tShieldSystem's constructor.
    tIndividualShipSystem* system = this;
    system->vfunction49(0x80 - field_14);
    int level = 0x80 - field_10;
    system->vfunction47(level);
    int post = 7;
    // HYPOTHESIS: read by index, as in tShieldSystem's constructor: +0xc is the system's type.
    field_0c = ((const int*)pEntry)[3];
    switch (field_0c)
    {
    case 0x69:
        field_1c = 0x14;
        field_78 = 0;
        vfunction94(0, -1);
        post = 6;
        break;
    case 0x68:
        field_1c = 0x14;
        field_78 = 0;
        vfunction94(0, -1);
        post = 2;
        break;
    case 0x67:
        field_1c = 0x14;
        field_78 = 0;
        vfunction94(0, -1);
        post = 3;
        break;
    case 0x66:
        field_1c = 0x14;
        field_78 = 0;
        vfunction94(0, -1);
        post = 4;
        break;
    case 0x65:
        field_1c = 0x14;
        field_78 = 0;
        vfunction94(0, -1);
        post = 0;
        break;
    case 0x64:
        field_1c = 0x14;
        field_78 = 0;
        vfunction94(0, -1);
        post = 5;
        break;
    case 0x63:
        field_1c = 0x14;
        field_78 = 0;
        vfunction94(0, -1);
        post = 1;
        break;
    }
    field_18 = fn_00453c60("Officer", 1, 0);
    field_80 = 3;
    field_84 = 0;
    field_88 = "";
    if (post != 7)
    {
        tString group(g_0083e2ec[field_2c->vfunction108()->field_86c]);
        group += g_00840030[post];
        field_88 = g_008f5118.mGetRandStr(group.mCharStr());
    }
}

// FUNCTION: STARFLEETOP 0x0043a499
long tOfficerSystem::vfunction101()
{
    return field_80;
}

// FUNCTION: STARFLEETOP 0x0043a4a7
void tOfficerSystem::vfunction105(const tString& param_1)
{
    field_88 = param_1;
}

// FUNCTION: STARFLEETOP 0x0043a4b9
tString* tOfficerSystem::vfunction106()
{
    return &field_88;
}

// FUNCTION: STARFLEETOP 0x0043a520
void tOfficerSystem::vfunction104()
{
    gObject_0092deb4->vfunction94(field_80);
}

// FUNCTION: STARFLEETOP 0x0043a536
unsigned tOfficerSystem::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
    tRepairableShipSystem::mStreamOutSystemSpecificData(s, aFlags, mode);
    if ((aFlags & 0x08) > 0)
    {
        aFlags = vfunction24((int)&s, aFlags, mode);
        fn_0040ec85(4, &field_80, s, mode, "fOfficerRank");
    }
    else if ((aFlags & 0x20) > 0)
    {
    }
    else if ((aFlags & 0x80) > 0)
    {
        aFlags = vfunction24((int)&s, aFlags, mode);
        fn_0040ec85(4, &field_80, s, mode, "fOfficerRank");
    }
    return aFlags;
}
