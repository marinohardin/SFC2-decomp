// Unit:      unsorted/tFx_Fissure.cpp
// Functions: 0x004f3c0d to 0x004f3c84, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

extern const float g_007aa2c0;

// HYPOTHESIS: a virtual in the original (the symbol table's evidence is the vtable);
// the other slots are not declared here.
class tFx_Fissure
{
public:
    float fn_004f3c7d();
};

// FUNCTION: STARFLEETOP 0x004f3c7d
float tFx_Fissure::fn_004f3c7d()
{
    return g_007aa2c0;
}
