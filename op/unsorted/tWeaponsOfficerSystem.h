//	tWeaponsOfficerSystem.h: the weapons officer.
// Evidence:  class (RTTI; vftable 0x0079bdfc; original file unknown)

#ifndef tWeaponsOfficerSystem_h
#define tWeaponsOfficerSystem_h 1

#include "unsorted/tOfficerSystem.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tObfuscatedNumber.h"

// HYPOTHESIS: only what 0x0043ccf9, 0x0043ce89, 0x0043d007, 0x0043d046 and 0x0043d064 need; the
// member names and types are guesses.
class tWeaponsOfficerSystem : public tOfficerSystem
{
public:
    // body at 0x0043ccf9 (ret 0x10)
    tWeaponsOfficerSystem(fn_owner_type* param_1, tIndividualShipSystem* param_2, const tShipSystemEntry* param_3, int param_4);
    // No destructor is declared: 0x0043ce16 stores no vftable of this class, as VC6's implicit one
    // does; its scalar deleting destructor is 0x0043cdfa.
    void fn_0043ce89(bool param_1);
    void fn_0043d046();
    // vftable slot 38 (body at 0x0043d007)
    virtual void vfunction39(float param_1);
    // vftable slot 75 (body at 0x0043d064)
    virtual float vfunction76(float param_1, float param_2);
    // HYPOTHESIS: lays the mine; the flag says which kind (field_fa or field_f9).
    void fn_0043d1da(bool param_1);

    float field_b0;
    tMinMaxFloat field_b4;
    tValue<long> field_d8;
    // HYPOTHESIS: the place; the constructor of this member touches only the key.
    tObfuscatedNumber field_f4;
    bool field_f8;
    bool field_f9;
    bool field_fa;
    char pad_fb[0x104 - 0xfb];
    bool field_104;
    bool field_105;
};

// 0x0043a591 allocates 0x108 bytes for it.
typedef char tWeaponsOfficerSystem_size_is_0x108[ sizeof( tWeaponsOfficerSystem ) == 0x108 ? 1 : -1 ];

#endif	// tWeaponsOfficerSystem_h
