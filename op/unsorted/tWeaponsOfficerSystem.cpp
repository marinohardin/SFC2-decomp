// Unit:      unsorted/tWeaponsOfficerSystem.cpp
// Functions: 0x0043ccf9 to 0x0043d064, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tValueBase.h"

// HYPOTHESIS: only what 0x0043d046 needs. The virtuals and the base classes are not declared
// here; the member names and types are guesses.
class tWeaponsOfficerSystem
{
public:
    void fn_0043d046();

    char pad_00[0xb0];
    float field_b0;
    tMinMaxFloat field_b4;
};

// HYPOTHESIS: the symbol table gives this address no class. It sits among functions of
// tWeaponsOfficerSystem, so it is placed here.
// FUNCTION: STARFLEETOP 0x0043d046
void tWeaponsOfficerSystem::fn_0043d046()
{
    tMinMaxFloat *value = &field_b4;
    value->vfunction3(field_b0 * 2.0f);
}
