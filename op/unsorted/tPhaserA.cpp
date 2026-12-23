//	tPhaserA.cpp: tPhaserA's members from 0x004e4556 to 0x004e48e4 (original file unknown).
// Evidence:  class (functions of this class outside every evidenced unit)

#include "unsorted/fn_0040ce21_type.h"
#include "unsorted/tPhaserA.h"

// HYPOTHESIS: the per-type table passed with its entry count, of the same kind as
// tPhaserBank's tables.
extern const float g_00856dd0[];

// HYPOTHESIS: the member of the 0x148 object that 0x004d6fd4 is, declared as its unit
// defines it.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);

// HYPOTHESIS: declared as the symbol table has 0x0050bfaa. The original loads the 0x148 object
// into ecx before this call, so it is probably a member of that object.
void fn_0050bfaa(void);

// FUNCTION: STARFLEETOP 0x004e4616
unsigned tPhaserA::mStreamOutSystemSpecificData(tSFCStream &s, unsigned aFlags, unsigned mode)
{
    static fn_0040ce21_type marker("tPhaserA::mStreamOutSystemSpecificData");
    return tBaseWeapon::mStreamOutSystemSpecificData(s, aFlags, mode);
}

// FUNCTION: STARFLEETOP 0x004e465b
void tPhaserA::vfunction148()
{
    // MATCH-ONLY: the cast passes the 0x148 object in ecx to the symbol the table names.
    ((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
    // MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
    fn_004d6fd4((fn_004d77ec_type*)&field_148);
    field_148.fn_004d6f22(g_00856dd0, 9);
}

// HYPOTHESIS: two constants at fixed addresses, 4.0 and 2.0 by the analysis; names not known.
extern const float g_007a82b8;
extern const float g_007a82bc;

// FUNCTION: STARFLEETOP 0x004e4680
void tPhaserA::vfunction65(char param_1)
{
    field_fc = param_1;
    field_38 = g_007a82b8;
    fMainWeaponPowerRequest = g_007a82bc;
    vfunction124(fHolding);
}

// FUNCTION: STARFLEETOP 0x004e46ae
void tPhaserA::vfunction124(int param_1)
{
    fHolding = param_1;
    float value = (4 - param_1) * fMainWeaponPowerRequest;
    vfunction71(param_1 * g_007a82bc);
    field_34 = value;
}

// FUNCTION: STARFLEETOP 0x004e46f4
float tPhaserA::vfunction143(char param_1, unsigned char param_2)
{
    // HYPOTHESIS: param_2 (ret 8) is unused, as in tPhaserBank's override.
    if (param_1 == -1 || (param_1 >= fHolding && param_1 < vfunction106()))
        return 2.0f;
    return 0.0f;
}

// HYPOTHESIS: a third constant after the two above, 2.0 by its use; name not known.
extern const float g_007a82c0;

// FUNCTION: STARFLEETOP 0x004e4727
float tPhaserA::vfunction142(char param_1, unsigned char param_2)
{
    // HYPOTHESIS: param_2 (ret 8) is unused, as in vfunction143.
    if (param_1 == -1 || (param_1 < fHolding && param_1 < vfunction106()))
        return g_007a82c0;
    return 0.0f;
}

// HYPOTHESIS: a per-row byte table; name not known.
extern const unsigned char g_00856d98[];

// FUNCTION: STARFLEETOP 0x004e48cc
float tPhaserA::vfunction118(unsigned char param_1)
{
    return g_00856d98[param_1];
}

// 1/6, as the other weapons' units declare it.
extern float g_0079bc20;

// FUNCTION: STARFLEETOP 0x004e48e4
float tPhaserA::vfunction114(unsigned char param_1, int param_2, int param_3)
{
    // HYPOTHESIS: param_2 is unused, as in tPhaserB's override.
    if (param_1 >= 9)
        return 0.0f;
    float total = 0.0f;
    for (int i = param_3; i < 6; i++)
        total += g_00856d98[i * 9 + param_1];
    return total * g_0079bc20;
}
