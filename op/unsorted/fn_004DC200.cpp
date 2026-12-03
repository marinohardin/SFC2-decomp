// Unit:      unsorted/fn_004DC200.cpp
// Functions: 0x004dc200 to 0x004dc7da, 15 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// The symbol table gives no class. The object arrives in ecx and has four floats at +0x490 and
// four integers at +0x4a0.
// HYPOTHESIS: a non-virtual tESG2 method (it lies among tESG2's virtuals; tESG2 is 0x508 bytes).
// MATCH-ONLY: a __fastcall free function with raw offsets, until tESG2 declares these members.

// FUNCTION: STARFLEETOP 0x004dc734
void __fastcall fn_004dc734(char* self)
{
    float* values = (float*)(self + 0x490);
    for (int i = 0; i < 4; i++)
    {
        if (values[i] != 0.0f)
        {
            ((int*)values)[i + 4] = 0;
            values[i] = 0.0f;
        }
    }
}
