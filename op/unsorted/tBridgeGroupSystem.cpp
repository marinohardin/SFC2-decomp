//	tBridgeGroupSystem.cpp
// Evidence:  class (original file unknown)

#include "unsorted/tIndividualShipSystem.h"
#include "unsorted/tIndividualShipSystemList.h"

class tBridgeGroupSystem : public tIndividualShipSystem
{
public:
    virtual ~tBridgeGroupSystem();
    virtual int vfunction17();

    char pad58[0x94 - 0x58];
    // Slot 16 adds field_94 * field_a4 / 32 to the base value; their meanings are not known.
    float field_94;
    char pad98[0xa4 - 0x98];
    int field_a4;
};

// FUNCTION: STARFLEETOP 0x00436f12
int tBridgeGroupSystem::vfunction17()
{
    int value = tIndividualShipSystem::vfunction17();
    float level = field_94 * 0.03125f;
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
