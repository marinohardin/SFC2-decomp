//	tSecurityOfficerSystem.h: tSecurityOfficerSystem. Its functions are in
//	unsorted/tSecurityOfficerSystem.cpp.
// Evidence:  class (RTTI; original file unknown)

#ifndef tSecurityOfficerSystem_h
#define tSecurityOfficerSystem_h 1

// HYPOTHESIS: only what 0x0043ca04 and 0x0043ca2b need. The virtuals and the base classes are
// not declared here; the member names and types are guesses.
class tSecurityOfficerSystem
{
public:
    // Adds a value to the list at +0xb0 (at most 8); false when it is full.
    bool fn_0043ca04(int value);
    // 0x0043ca2b removes every entry equal to the value from the list at +0xb0, closing the gap,
    // and returns whether it found one; tHitNRunBtn::vfunction43 (0x004d6adb) calls it.
    bool fn_0043ca2b(int value);

    char pad_00[0xb0];
    int field_b0[8];
    int field_d0;
};

#endif	// tSecurityOfficerSystem_h
