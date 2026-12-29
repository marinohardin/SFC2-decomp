//	tScienceOfficerSystem.h: tScienceOfficerSystem, the science officer's station.
// Evidence:  RTTI (base tOfficerSystem), vftable 0x0079b24c; original file unknown.

#ifndef tScienceOfficerSystem_h
#define tScienceOfficerSystem_h 1

#include "unsorted/tOfficerSystem.h"

// The vftable overrides slots 22, 38, 71 and 75; the scalar deleting destructor is 0x0043a874.
// field_3c and field_40 are tIndividualShipSystem's floats.
class tScienceOfficerSystem : public tOfficerSystem
{
public:
    // body at 0x0043a890 (unsorted/tScienceOfficerSystem_0043A874.cpp)
    // Inline in 0x0043a591, which calls the base's constructor, stores this class's vftable and
    // sets three members.
    tScienceOfficerSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag)
        : tOfficerSystem(pOwner, pGroup, pEntry, nFlag)
    {
        field_b0 = false;
        field_bc = 0.0f;
        field_b4 = -1.0f;
    }
    virtual ~tScienceOfficerSystem();
	// slot 22 (0x0043c8c3)
    virtual unsigned mStreamOutSystemSpecificData(tSFCStream &s, unsigned int aFlags, unsigned int mode);
	// slot 38 (0x0043c802)
    virtual void vfunction39(float param_1);
	// slot 71 (0x0043c783)
    virtual float vfunction72();
	// slot 75 (0x0043c7ac)
    virtual float vfunction76(float param_1, float param_2);
    int fn_0043c798();
    void fn_0043c79f(int value);
    void fn_0043c89e();
    // HYPOTHESIS: a member of this class: 0x004a6cd1 calls it on what the ship systems' slot 82 returns.
    float fn_0043c955();

    // HYPOTHESIS: the names and types are guesses from the functions above; tOfficerSystem
    // ends at +0xb0.
    bool field_b0;
    char pad_b1[3];
    float field_b4;
    int field_b8;
    // HYPOTHESIS: slot 38 counts it up to 1.0 while field_b0 is set and clears it otherwise.
    float field_bc;
};

// HYPOTHESIS: 0xc0 bytes: the members above, rounded up to the class's 8-byte alignment.
typedef char tScienceOfficerSystem_size_is_0xc0[ sizeof( tScienceOfficerSystem ) == 0xc0 ? 1 : -1 ];

#endif	// tScienceOfficerSystem_h
