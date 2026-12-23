//	tBridgeGroupSystem.cpp
// Evidence:  class (original file unknown)

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "Tiger/tvectormath.h"
#include "unsorted/tBridgeSystem.h"
#include "unsorted/tFlagBridgeSystem.h"
#include "unsorted/tEmergencyBridgeSystem.h"
#include "unsorted/tAuxilliaryControlSystem.h"

// Defined in unsorted/fn_0040D63F.cpp: each saves or loads one value under a name.
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eafc(unsigned char* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eb35(float* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eb6e(tPoint3* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ec4c(double* value, tSFCStream& buf, unsigned char flags, char* name);

class tBridgeGroupSystem : public tIndividualShipSystem
{
public:
    // HYPOTHESIS: (owner, group, entries, number of entries), the owner and group as
    // tBridgeSystem's constructor takes them; an entry is five ints, its kind the fourth.
    tBridgeGroupSystem(int param_1, int param_2, int* param_3, int param_4);
    virtual ~tBridgeGroupSystem();
    virtual int vfunction17();
    // vftable slot 22 (body at 0x00437557).
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
    // vftable slot 38 (body at 0x004376c5).
    virtual void vfunction39(float param_1);
    void fn_00437804();

    // The f names are the labels slot 22 streams the members under.
    long fNumberOfSubShips;
    long fBridgeCommandType;
    long fBridgeCommandAttitude;
    // HYPOTHESIS: the member's spelling; its label is "fPrimaryAttacker Array", with a space.
    long fPrimaryAttacker_Array[8];
    tPoint3 fTargetPosition;
    unsigned char fIsLosttoAttacker;
    char pad91[0x94 - 0x91];
    // Slot 16 adds fFriendlyBParties * field_a4 / 32 to the base value.
    float fFriendlyBParties;
    // HYPOTHESIS: two 16-bit values; the constructor clears them.
    short field_98;
    short field_9a;
    float fUnFriendlyBParties;
    long fPrimaryAttacker;
    int field_a4;
    double fTurnsTillNextFight;
    // HYPOTHESIS: four member systems; slot 38 adds up what their slot 9 returns.
    tIndividualShipSystem* field_b0;
    tIndividualShipSystem* field_b4;
    tIndividualShipSystem* field_b8;
    tIndividualShipSystem* field_bc;
    // HYPOTHESIS: a strength total; negative until slot 38 works it out.
    float field_c0;
    // HYPOTHESIS: the owner's fleet ID; negative until slot 38 reads it.
    int field_c4;
};

// FUNCTION: STARFLEETOP 0x00436f12
int tBridgeGroupSystem::vfunction17()
{
    int value = tIndividualShipSystem::vfunction17();
    float level = fFriendlyBParties * 0.03125f;
    return (int)(level * field_a4 + value);
}

// FUNCTION: STARFLEETOP 0x00436f3e
tBridgeGroupSystem::tBridgeGroupSystem(int param_1, int param_2, int* param_3, int param_4)
{
    field_28 = param_2;
    // HYPOTHESIS: param_1 is the owning ship.
    field_2c = (fn_owner_type*)param_1;
    field_0c = 0x4f;
    field_1c = 0x14;
    field_24 = new tIndividualShipSystemList;
    field_b0 = 0;
    field_b4 = 0;
    field_b8 = 0;
    field_bc = 0;
    for (int i = 0; i < param_4; i++)
    {
        switch (param_3[3])
        {
        case 0x50:
            field_b0 = new tBridgeSystem(param_1, (int)this, param_3, 1);
            field_24->vfunction22(field_b0);
            break;
        case 0x51:
            field_b4 = new tFlagBridgeSystem(param_1, (int)this, param_3, 1);
            field_24->vfunction22(field_b4);
            break;
        case 0x52:
            field_b8 = new tEmergencyBridgeSystem(param_1, (int)this, param_3, 1);
            field_24->vfunction22(field_b8);
            break;
        case 0x61:
            field_bc = new tAuxilliaryControlSystem(param_1, (int)this, param_3, 1);
            field_24->vfunction22(field_bc);
            break;
        }
        param_3 += 5;
    }
    fFriendlyBParties = 0.0f;
    fPrimaryAttacker = -1;
    fUnFriendlyBParties = 0.0f;
    fTurnsTillNextFight = 0.0;
    fIsLosttoAttacker = false;
    field_98 = 0;
    field_9a = 0;
    field_a4 = fn_00453c60("Marine", 1, 0);
    field_c0 = -1.0f;
    field_c4 = field_2c->vfunction108()->field_60;
}

extern float g_00799ed0;

// HYPOTHESIS: eight of the ten values run from 0 to 31; 0x00453dc4 adds to some of them.
// FUNCTION: STARFLEETOP 0x00437153
tIndividualShipSystemList::tIndividualShipSystemList()
{
    (&m4ec)->vfunction5(0.0f);
    (&m4ec)->vfunction4(g_00799ed0);
    (&m4ec)->vfunction3(0.0f);
    tMinMaxFloat* value = &m510;
    value->vfunction5(0.0f);
    value->vfunction4(g_00799ed0);
    value->vfunction3(0.0f);
    value = &m4a4;
    value->vfunction5(0.0f);
    value->vfunction4(g_00799ed0);
    value->vfunction3(0.0f);
    value = &m4c8;
    value->vfunction5(0.0f);
    value->vfunction4(g_00799ed0);
    value->vfunction3(0.0f);
    value = &m45c;
    value->vfunction5(0.0f);
    value->vfunction4(g_00799ed0);
    value->vfunction3(0.0f);
    value = &m480;
    value->vfunction5(0.0f);
    value->vfunction4(g_00799ed0);
    value->vfunction3(0.0f);
    value = &m538;
    value->vfunction5(0.0f);
    value->vfunction4(g_00799ed0);
    value->vfunction3(0.0f);
    value = &m55c;
    value->vfunction5(0.0f);
    value->vfunction4(g_00799ed0);
    value->vfunction3(0.0f);
}

// FUNCTION: STARFLEETOP 0x004373f7
bool tIndividualShipSystemList::vfunction23(tIndividualShipSystem* pSystem)
{
    if (mRemoveFromList(pSystem) == true)
    {
        delete pSystem;
        return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x0043741c
bool tIndividualShipSystemList::vfunction24()
{
    mDeleteListMembers();
    return true;
}

// FUNCTION: STARFLEETOP 0x00437424
// FUNCTION: STARFLEETOP 0x00437440
tIndividualShipSystemList::~tIndividualShipSystemList()
{
}

// The original body only stores the vftable and goes on to the base destructor.
// FUNCTION: STARFLEETOP 0x00437529
// FUNCTION: STARFLEETOP 0x00437545
tBridgeGroupSystem::~tBridgeGroupSystem()
{
}

// HYPOTHESIS: a getter of the dword at +0xc4, probably an inline member of a class not yet
// identified; written as a free __fastcall function, which takes the object in the same way.
// FUNCTION: STARFLEETOP 0x00437550
int __fastcall fn_00437550(const char* object)
{
    return *(const int*)(object + 0xc4);
}

// FUNCTION: STARFLEETOP 0x00437557
unsigned tBridgeGroupSystem::mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode)
{
    if ((aFlags & 0x08) > 0)
    {
        aFlags = vfunction24((int)&s, aFlags, mode);
        fn_0040e9df(&fNumberOfSubShips, s, mode, "fNumberOfSubShips");
        fn_0040e9df(&fBridgeCommandType, s, mode, "fBridgeCommandType");
        fn_0040e9df(&fBridgeCommandAttitude, s, mode, "fBridgeCommandAttitude");
        fn_0040eb6e(&fTargetPosition, s, mode, "fTargetPosition");
        fn_0040eafc(&fIsLosttoAttacker, s, mode, "fIsLosttoAttacker");
        fn_0040eb35(&fFriendlyBParties, s, mode, "fFriendlyBParties");
        fn_0040eb35(&fUnFriendlyBParties, s, mode, "fUnFriendlyBParties");
        fn_0040e9df(&fPrimaryAttacker, s, mode, "fPrimaryAttacker");
        fn_0040ec4c(&fTurnsTillNextFight, s, mode, "fTurnsTillNextFight");
        for (int i = 0; i < 8; i++)
            fn_0040e9df(&fPrimaryAttacker_Array[i], s, mode, "fPrimaryAttacker Array");
    }
    else if ((aFlags & 0x20) > 0)
    {
    }
    else if ((aFlags & 0x80) > 0)
    {
        aFlags = vfunction24((int)&s, aFlags, mode);
    }
    else if ((aFlags & 0x40) > 0)
    {
        aFlags = vfunction24((int)&s, aFlags, mode);
        fn_0040eafc(&fIsLosttoAttacker, s, mode, "fIsLosttoAttacker");
        fn_0040eb35(&fFriendlyBParties, s, mode, "fFriendlyBParties");
        fn_0040eb35(&fUnFriendlyBParties, s, mode, "fUnFriendlyBParties");
    }
    return aFlags;
}

// FUNCTION: STARFLEETOP 0x004376c5
// HYPOTHESIS: per-frame update; adds up the elapsed time in field_50 and, once per interval,
// takes it off fTurnsTillNextFight and calls 0x00437804 when that runs out.
void tBridgeGroupSystem::vfunction39(float param_1)
{
    field_50 += param_1;
    double now = g_00c7c148;
    if (now - field_48 >= 100000.0)
    {
        fn_0090be9c_type* source = g_0090be9c;
        field_48 = (double)source->vfunction7() / (double)source->field_20 * 100000.0 + now;
        param_1 = field_50;
        field_50 = 0.0f;
        fTurnsTillNextFight -= param_1;
        if (fTurnsTillNextFight < 0.0)
        {
            fTurnsTillNextFight = 0.03125;
            fn_00437804();
        }
        if (field_c4 < 0)
        {
            field_c4 = field_2c->vfunction108()->field_60;
        }
        if (field_c0 < 0.0f)
        {
            int first = field_b0 ? field_b0->vfunction10() : 0;
            int second = field_b4 ? field_b4->vfunction10() : 0;
            int third = field_b8 ? field_b8->vfunction10() : 0;
            int fourth = field_bc ? field_bc->vfunction10() : 0;
            field_c0 = (first + second + third + fourth) * 32.0f + fFriendlyBParties;
        }
    }
}
