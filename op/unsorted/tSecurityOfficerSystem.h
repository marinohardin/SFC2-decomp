//	tSecurityOfficerSystem.h: tSecurityOfficerSystem. Its functions are in
//	unsorted/tSecurityOfficerSystem.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef tSecurityOfficerSystem_h
#define tSecurityOfficerSystem_h 1

#include "unsorted/tOfficerSystem.h"

// HYPOTHESIS: only what 0x0043a591, 0x0043ca04 and 0x0043ca2b need. The class's override
// 0x0043ca94 is not declared here; the member names and types are guesses.
class tSecurityOfficerSystem : public tOfficerSystem
{
public:
    // body at 0x0043c96c
    tSecurityOfficerSystem(fn_owner_type* pOwner, tIndividualShipSystem* pGroup, const tShipSystemEntry* pEntry, int nFlag);
    // body at 0x0043c9c0; scalar deleting destructor 0x0043c9a4.
    virtual ~tSecurityOfficerSystem();
    // Adds a value to the list at +0xb0 (at most 8); false when it is full.
    bool fn_0043ca04(int value);
    // 0x0043ca2b removes every entry equal to the value from the list at +0xb0, closing the gap,
    // and returns whether it found one; tHitNRunBtn::vfunction43 (0x004d6adb) calls it.
    bool fn_0043ca2b(int value);

    int field_b0[8];
    int field_d0;
    // HYPOTHESIS: the name and type; the constructor clears it.
    int field_d4;
    // HYPOTHESIS: a flag tSecurityPanel's 0x0048d2b4 toggles and 0x0048d22c shows.
    bool field_d8;
    char pad_d9[0xe0 - 0xd9];
};

// 0x0043a591 allocates 0xe0 bytes for it.
typedef char tSecurityOfficerSystem_size_is_0xe0[ sizeof( tSecurityOfficerSystem ) == 0xe0 ? 1 : -1 ];

#endif	// tSecurityOfficerSystem_h
