// Unit:      unsorted/tScienceOfficerSystem.cpp
// Functions: 0x0043c783 to 0x0043c8c3, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only what 0x0043c783 and 0x0043c798 need. The earlier slots and the base
// classes are not declared here; the member names and types are guesses.
class tScienceOfficerSystem
{
public:
    virtual float fn_0043c783();
    int fn_0043c798();

    char pad_04[0x38];
    float field_3c;
    float field_40;
    char pad_44[0x6c];
    bool field_b0;
    char pad_b1[7];
    int field_b8;
};

// FUNCTION: STARFLEETOP 0x0043c783
float tScienceOfficerSystem::fn_0043c783()
{
    if (!field_b0)
        field_3c = 0.0f;
    return field_40 = field_3c;
}

// HYPOTHESIS: the symbol table gives this address no class. It is placed on
// tScienceOfficerSystem because it follows one function of that class and precedes others.
// FUNCTION: STARFLEETOP 0x0043c798
int tScienceOfficerSystem::fn_0043c798()
{
    return field_b8;
}
