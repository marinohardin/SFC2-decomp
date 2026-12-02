// Unit:      unsorted/fn_0044E000.cpp
// Functions: 0x0044e236 to 0x0044e547, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only what 0x0044e547 needs. The symbol table puts it in this class's vtable
// (Ghidra calls it slot 100); the earlier slots and the base classes are not declared here.
class tOfficerSystem
{
public:
    virtual void vfunction100(long param_1);

    char pad_04[0x7c];
    // HYPOTHESIS: the type; the bytes only show a four-byte store.
    long field_80;
};

// FUNCTION: STARFLEETOP 0x0044e547
void tOfficerSystem::vfunction100(long param_1)
{
    field_80 = param_1;
}
