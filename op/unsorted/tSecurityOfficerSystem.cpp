// Unit:      unsorted/tSecurityOfficerSystem.cpp
// Functions: 0x0043c96c to 0x0043ca94, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only what 0x0043ca04 needs. The virtuals and the base classes are not declared
// here; the member names and types are guesses.
class tSecurityOfficerSystem
{
public:
    bool fn_0043ca04(int value);

    char pad_00[0xb0];
    int field_b0[8];
    int field_d0;
};

// HYPOTHESIS: the symbol table gives this address no class. It sits among functions of
// tSecurityOfficerSystem, so it is placed here.
// FUNCTION: STARFLEETOP 0x0043ca04
bool tSecurityOfficerSystem::fn_0043ca04(int value)
{
    bool result = true;
    int& count = field_d0;
    if (count >= 8)
        result = false;
    else
        field_b0[count++] = value;
    return result;
}
