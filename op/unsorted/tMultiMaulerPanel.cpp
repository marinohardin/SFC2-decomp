// Unit:      unsorted/tMultiMaulerPanel.cpp
// Functions: 0x00495348 to 0x004953b6, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiMaulerPanel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: points at "A6_MAULER", the panel's name.
extern const char *g_0084d1bc;

// Defined in unsorted/fn_004D3143.cpp; reads the value of a named radio in a group.
long fn_004d3551( long arg1, long arg2 );

// FUNCTION: STARFLEETOP 0x00495348
void tMultiMaulerPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1bc;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = pWeapon->vfunction64() ? 2 : 1;
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other = pWeapon->vfunction64() ? 2 : 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_MAULER", "MaulerRadio", mode );
}

// FUNCTION: STARFLEETOP 0x004953b6
void tMultiMaulerPanel::vfunction5( int *p )
{
	if ( *p == 0x100b4 )
	{
		tBaseWeapon *pWeapon = 0;
		// The radio's values start at 1.
		int mode = fn_004d3551( (long)"A6_MAULER", (long)"MaulerRadio" ) - 1;
		switch ( mode )
		{
		case 0:
			while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
				pWeapon->vfunction63();
			break;
		case 1:
			while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
			{
				pWeapon->vfunction62();
				vfunction2( 1 );
			}
			break;
		}
	}
}
