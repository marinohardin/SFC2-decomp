// Unit:      unsorted/tScienceOfficerSystem.cpp
// Functions: 0x0043c783 to 0x0043c8c3, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only what 0x0043c783 needs. The earlier slots and the base classes are not
// declared here; the member names and the bool type are guesses.
class tScienceOfficerSystem
{
public:
    virtual float fn_0043c783();

    char pad_04[0x38];
    float field_3c;
    float field_40;
    char pad_44[0x6c];
    bool field_b0;
};

// FUNCTION: STARFLEETOP 0x0043c783
float tScienceOfficerSystem::fn_0043c783()
{
    if (!field_b0)
        field_3c = 0.0f;
    return field_40 = field_3c;
}
