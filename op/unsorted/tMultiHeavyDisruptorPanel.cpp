// Unit:      unsorted/tMultiHeavyDisruptorPanel.cpp
// Functions: 0x00494bc4 to 0x00494cb4, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMultiHeavyDisruptorPanel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

// HYPOTHESIS: points at "A6_DISRUPTORH", the panel's name.
extern const char *g_0084d1a8;

// FUNCTION: STARFLEETOP 0x00494bc4
void tMultiHeavyDisruptorPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1a8;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
	{
		if ( pWeapon->vfunction64() )
			mode = pWeapon->vfunction66() == 1 ? 3 : 2;
		else
			mode = 1;
	}
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other;
		if ( pWeapon->vfunction64() )
			other = pWeapon->vfunction66() == 1 ? 3 : 2;
		else
			other = 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_DISRUPTORH", "DisruptHRadio", mode );
}

// FUNCTION: STARFLEETOP 0x00494c5e
tBaseWeapon *tMultiHeavyDisruptorPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	while ( !pWeapon )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( !pWeapon )
			return 0;
		if ( pWeapon->vfunction13() != 8 )
			pWeapon = 0;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x00494c90
void tMultiHeavyDisruptorPanel::vfunction7()
{
	fn_004d3340( "A6_DisruptorH_Gauge_2" );
	fn_004d3340( "A6_DisruptorH_Gauge_3" );
	fn_004d3340( "A6_DisruptorH_Gauge_4" );
}
