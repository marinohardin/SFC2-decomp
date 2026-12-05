//	tPhaserA.cpp: tPhaserA's members from 0x004e4556 to 0x004e48e4 (original file unknown).
// Evidence:  class (functions of this class outside every evidenced unit)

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

// FUNCTION: STARFLEETOP 0x004e465b
void tPhaserA::vfunction148()
{
    fn_0050bfaa();
    // MATCH-ONLY: the cast; 0x004d6fd4 is claimed as a __fastcall free function.
    fn_004d6fd4((fn_004d77ec_type*)&field_148);
    field_148.fn_004d6f22(g_00856dd0, 9);
}
