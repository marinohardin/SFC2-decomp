//	tPhaserXPanel.cpp: tPhaserXPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tPlayerShadow.h"

#include "unsorted/tArea6Panel.h"

class tPhaserXPanel : public tArea6Panel
{
public:
	tPhaserXPanel( tBaseWeapon *weapon );
	virtual void vfunction5( int *p );					// slot 4, 0x00490ac5
};

// The panel's name: a pointer to a string.
extern const char *g_0084d160;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 13).
extern tPlayerShadow *g_00917cdc;

// FUNCTION: STARFLEETOP 0x00490a40
tPhaserXPanel::tPhaserXPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d160;
	g_00917cdc->vfunction11( weapon );
	field_04 = weapon;
	int mode;
	if( weapon->vfunction64() )
	{
		char m = weapon->vfunction66();
		mode = m == 1 ? 2 : 1;
	}
	else
		mode = 0;
	fn_004d3564( "A6_PHASERX", "PhaserXRadio", mode + 1 );
}

// FUNCTION: STARFLEETOP 0x00490ac5
void tPhaserXPanel::vfunction5( int *p )
{
	if( *p != 0x100a7 )
		return;
	switch( fn_004d3551( (long)"A6_PHASERX", (long)"PhaserXRadio" ) )
	{
	case 1:
		field_04->vfunction63();
		break;
	case 2:
		field_04->vfunction62();
		vfunction2( 2 );
		field_04->vfunction65( 0 );
		break;
	case 3:
		field_04->vfunction62();
		vfunction2( 2 );
		field_04->vfunction65( 1 );
		break;
	}
}
