//	tPPDPanel.cpp: tPPDPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tPlayerShadow.h"

#include "unsorted/tPPDPanel.h"

// The panel's name: a pointer to "A6_PPD" (Ghidra's string references).
extern const char *g_0084d174;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 13).
extern tPlayerShadow *g_00917cdc;

// FUNCTION: STARFLEETOP 0x00490100
tPPDPanel::tPPDPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d174;
	g_00917cdc->vfunction14( weapon );
	field_04 = weapon;
	int mode;
	if( weapon->vfunction64() )
	{
		char m = weapon->vfunction66();
		mode = m == 1 ? 2 : ( m == 2 ? 3 : 1 );
	}
	else
		mode = 0;
	fn_004d3564( "A6_PPD", "PPDRadio", mode + 1 );
}

// FUNCTION: STARFLEETOP 0x0049152a
void tPPDPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "A6_Photon_Gauge_2" );
	case 1:
		fn_004d3340( "A6_Photon_Gauge_3" );
	case 2:
		fn_004d3340( "A6_Photon_Gauge_4" );
	}
}
