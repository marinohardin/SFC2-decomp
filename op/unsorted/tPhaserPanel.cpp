//	tPhaserPanel.cpp: tPhaserPanel, the area 6 panel of a phaser.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tArea6Panel.h"
#include "unsorted/tObject_0040ce21.h"

// The panel's name.
extern const char *g_0084d15c;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 10).
extern tPlayerShadow *g_00917cdc;

class tPhaserPanel : public tArea6Panel
{
public:
	tPhaserPanel( tBaseWeapon *weapon );
};

// FUNCTION: STARFLEETOP 0x00490900
tPhaserPanel::tPhaserPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d15c;
	if( weapon->vfunction64() )
		fn_004d3564( "A6_PHASER", "PhaserRadio", 2 );
	else
		fn_004d3564( "A6_PHASER", "PhaserRadio", 1 );
	field_04 = weapon;
	g_00917cdc->vfunction11( weapon );
	static tObject_0040ce21 marker( "A6 phaser" );
}
