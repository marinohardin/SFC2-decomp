//	tBridgeGroupSystem.cpp
// Evidence:  class (original file unknown)

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tIndividualShipSystemList.h"
#include "Tiger/tvectormath.h"

// Defined in unsorted/fn_0040D63F.cpp: each saves or loads one value under a name.
void fn_0040e9df(long* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eafc(unsigned char* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eb35(float* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040eb6e(tPoint3* value, tSFCStream& buf, unsigned char flags, char* name);
void fn_0040ec4c(double* value, tSFCStream& buf, unsigned char flags, char* name);

class tBridgeGroupSystem : public tIndividualShipSystem
{
public:
    virtual ~tBridgeGroupSystem();
    virtual int vfunction17();
    // vftable slot 22 (body at 0x00437557).
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);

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
    char pad98[0x9c - 0x98];
    float fUnFriendlyBParties;
    long fPrimaryAttacker;
    int field_a4;
    double fTurnsTillNextFight;
};

// FUNCTION: STARFLEETOP 0x00436f12
int tBridgeGroupSystem::vfunction17()
{
    int value = tIndividualShipSystem::vfunction17();
    float level = fFriendlyBParties * 0.03125f;
    return (int)(level * field_a4 + value);
}

// FUNCTION: STARFLEETOP 0x0043741c
bool tIndividualShipSystemList::vfunction24()
{
    vfunction19();
    return true;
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
