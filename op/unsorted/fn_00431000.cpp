// Unit:      unsorted/fn_00431000.cpp
// Functions: 0x00431821 to 0x00431e6e, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0060f640_str.h"
#include "unsorted/tNetControl.h"
#include "unsorted/tSFCCallback.h"

extern int g_008f5b3c;	// HYPOTHESIS: the network mode
extern int g_008f5b80;	// HYPOTHESIS: a set of flags
extern int g_008f5b84;	// HYPOTHESIS: the local player's id
extern char g_008f5b88;
extern fn_0060f640_str g_008f5b20;
extern tSFCCallback g_008f5ac0;

// HYPOTHESIS: outside modes 1 and 2 it does what fn_00431821 does.
// FUNCTION: STARFLEETOP 0x00431bf8
void tNetControl::fn_00431bf8()
{
	field_11 = 0;
	if( g_008f5b3c == 1 || g_008f5b3c == 2 )
	{
		field_8D00->fn_vtbl_1C( g_008f5b84 );
		g_008f5b88 = 0;
		g_008f5b80 = 4;
		g_008f5b20.fn_0060f810( "" );
	}
	else
		fn_00431821();
}

// FUNCTION: STARFLEETOP 0x00431c42
void tNetControl::fn_00431c42()
{
	if( g_008f5b3c == 1 || g_008f5b3c == 2 )
	{
		field_8D00->fn_vtbl_34( g_008f5b84 );
		g_008f5b88 = 0;
		g_008f5b80 = 2;
	}
	else
		fn_00431821();
}

// FUNCTION: STARFLEETOP 0x00431e04
int tNetControl::fn_00431e04( long *aPlayer )
{
	*aPlayer = 0;
	switch( g_008f5ac0.fn_00430dea( aPlayer ) )
	{
	case 0:
		return 0;
	case 5005:
		return 3;
	case 5001:
		return 2;
	case 5000:
		return 1;
	}
	return 0;
}
