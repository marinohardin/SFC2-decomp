//	tTRBeam.cpp: tTRBeam's functions (original file unknown).
#include "unsorted/tTRBeam.h"

// HYPOTHESIS: the table handed to fn_004d6f22 with its entry count; its element type is not
// known.
extern char g_008575e8[];

// 0x004d6fd4 and 0x0050bfaa get the object at 0x148 in ecx, under the signatures their claim
// and the symbol table give them.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);
void fn_0050bfaa(void);

// HYPOTHESIS: clears the object at 0x148 and fills it from the beam's single table, as
// tPhaserXBank's 0x004e558a does.
// FUNCTION: STARFLEETOP 0x004eb428
void tTRBeam::vfunction148()
{
	// MATCH-ONLY: the cast passes the object in ecx to the symbol the table names.
	((void (__fastcall*)(fn_004e2895_field148_type*))fn_0050bfaa)(&field_148);
	fn_004d6fd4((fn_004d77ec_type*)&field_148);
	field_148.fn_004d6f22(g_008575e8, 6);
}
