// Unit:      unsorted/tMaulerPanel.cpp
// Functions: 0x00490f1d to 0x00490f90, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tPlayerShadow.h"

// The panel's name, a pointer to a string.
extern const char *g_0084d1bc;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 17).
extern tPlayerShadow *g_00917cdc;

// Defined in unsorted/fn_004D3143.cpp; reads the value of a named radio in a group.
long fn_004d3551( long arg1, long arg2 );

// HYPOTHESIS: tArea6Panel's slot 4 overridden, as in tPhaserAPanel.
class tMaulerPanel : public tArea6Panel
{
public:
	tMaulerPanel( tBaseWeapon *weapon );				// 0x00490f1d
	virtual void vfunction5( int *p );					// slot 4
};

// FUNCTION: STARFLEETOP 0x00490f1d
tMaulerPanel::tMaulerPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d1bc;
	g_00917cdc->vfunction17( weapon );
	if( weapon->vfunction64() )
		fn_004d3564( "A6_MAULER", "MaulerRadio", 2 );
	else
		fn_004d3564( "A6_MAULER", "MaulerRadio", 1 );
	field_04 = weapon;
}

// FUNCTION: STARFLEETOP 0x00490f90
void tMaulerPanel::vfunction5( int *p )
{
	if( *p == 0x100b4 )
	{
		switch( fn_004d3551( (long)"A6_MAULER", (long)"MaulerRadio" ) - 1 )	// the radio's values start at 1
		{
		case 0:
			{
				field_04->vfunction63();
				static tObject_0040ce21 offline( "A6 mauler offline" );
			}
			break;
		case 1:
			{
				vfunction2( 1 );
				field_04->vfunction62();
				static tObject_0040ce21 online( "A6 mauler online" );
			}
			break;
		}
	}
}
