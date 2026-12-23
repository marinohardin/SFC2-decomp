// Unit:      unsorted/tWeaponsOfficerSystem.cpp
// Functions: 0x0043ccf9 to 0x0043d064, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tOfficerSystem.h"
#include "unsorted/tValueBase.h"
#include "unsorted/tObfuscatedNumber.h"

// HYPOTHESIS: only what 0x0043ccf9 and 0x0043d046 need. The vftable's (0x0079bdfc) overrides
// 0x0043d007 and 0x0043d064 are not declared; the member names and types are guesses.
class tWeaponsOfficerSystem : public tOfficerSystem
{
public:
    // body at 0x0043ccf9 (ret 0x10)
    tWeaponsOfficerSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4);
    // body at 0x0043ce16; scalar deleting destructor 0x0043cdfa.
    virtual ~tWeaponsOfficerSystem();
    void fn_0043d046();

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

extern float g_00795620;

// FUNCTION: STARFLEETOP 0x0043ccf9
tWeaponsOfficerSystem::tWeaponsOfficerSystem(fn_owner_type* param_1, int param_2, int* param_3, int param_4)
    : tOfficerSystem(param_1, param_2, param_3, param_4), field_104(false)
{
    vfunction33_result* owner = vfunction33();
    if (owner && owner->field_86c == 2 && owner->field_874 != 1)
        field_104 = true;

    tMinMaxFloat* value = &field_b4;
    value->vfunction5(0.0f);
    value->vfunction4(1.0f);
    value->vfunction3(g_00795620);

    field_f8 = false;
    field_f9 = false;
    field_fa = false;
    field_105 = true;
    field_b0 = 0.0f;
}

// HYPOTHESIS: the symbol table gives this address no class. It sits among functions of
// tWeaponsOfficerSystem, so it is placed here.
// FUNCTION: STARFLEETOP 0x0043d046
void tWeaponsOfficerSystem::fn_0043d046()
{
    tMinMaxFloat *value = &field_b4;
    value->vfunction3(field_b0 * 2.0f);
}
