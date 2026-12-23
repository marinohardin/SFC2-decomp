//	tTRBeam.cpp: tTRBeam's functions (original file unknown).
#include "unsorted/tTRBeam.h"
#include "unsorted/tEntityMgr.h"

extern tEntityMgr g_008e1060;

// HYPOTHESIS: the table handed to fn_004d6f22 with its entry count; its element type is not
// known.
extern char g_008575e8[];

// 0x004d6fd4 and 0x0050bfaa get the object at 0x148 in ecx, under the signatures their claim
// and the symbol table give them.
void __fastcall fn_004d6fd4(fn_004d77ec_type* table);
void fn_0050bfaa(void);

// HYPOTHESIS: two byte tables indexed by vfunction118's argument; the first is used when
// fWeaponType is 0x21.
extern unsigned char g_008575a0[];
extern unsigned char g_008575c4[];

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

// FUNCTION: STARFLEETOP 0x004eb44d
int tTRBeam::vfunction133()
{
	field_f4 = g_008e1060.mGetDistanceFromEntities((tEntity*)vfunction33(), vfunction34());
	if (field_f4 < 250.0f)
		return 0;
	return 1;
}

// FUNCTION: STARFLEETOP 0x004eb76a
float tTRBeam::vfunction118(unsigned char param_1)
{
	if (fWeaponType != 0x21)
		return g_008575c4[param_1];
	return g_008575a0[param_1];
}
