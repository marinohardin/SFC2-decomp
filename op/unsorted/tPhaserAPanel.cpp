//	tPhaserAPanel.cpp: tPhaserAPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tObject_0040ce21.h"

// vtable 0x007a06a4: tArea6Panel's slots 4 and 6 overridden (slot 4 0x004910d0).
class tPhaserAPanel : public tArea6Panel
{
public:
	tPhaserAPanel( tBaseWeapon *weapon );				// 0x00491032
	virtual void vfunction7();							// slot 6
};

// The panel's name, a pointer to a string.
extern const char *g_0084d19c;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slot 18).
extern tPlayerShadow *g_00917cdc;

// FUNCTION: STARFLEETOP 0x00491032
tPhaserAPanel::tPhaserAPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d19c;
	g_00917cdc->vfunction18( weapon );
	if( weapon->vfunction64() )
		fn_004d3564( "A6_PHASERA", "PhaserARadio", 2 );
	else
		fn_004d3564( "A6_PHASERA", "PhaserARadio", 1 );
	field_04 = weapon;
	static tObject_0040ce21 marker( "A6 phaserA" );
}

// FUNCTION: STARFLEETOP 0x00491172
void tPhaserAPanel::vfunction7()
{
	switch ( field_04->vfunction104() )
	{
	case 0:
		fn_004d3340( "phaserAgauge2" );
	case 1:
		fn_004d3340( "phaserAgauge3" );
	case 2:
		fn_004d3340( "phaserAgauge4" );
	}
}
