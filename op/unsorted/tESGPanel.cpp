// Unit:      unsorted/tESGPanel.cpp
// Functions: 0x0048ff3c to 0x0049003b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tArea6Panel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tESG2.h"
#include "unsorted/tPlayerShadow.h"

// The panel's name.
extern const char *g_0084d170;
// HYPOTHESIS: the player object (tActualPlayer, through its base's vfunction6).
extern tPlayerShadow *g_00917cdc;

void* fn_0048ffc9(void* p);

// MATCH-ONLY: the two branches' radio calls, written once.
inline void SetRadius( int value )
{
	fn_004d3564( "A6_ESG", "ESGRadius", (int)fn_0048ffc9( (void*)value ) );
}

class tESGPanel : public tArea6Panel
{
public:
	tESGPanel( tBaseWeapon *weapon );					// 0x0048ff3c
};

// HYPOTHESIS: the weapon is an ESG (tESG2, for its slots past tBaseWeapon's last).
// FUNCTION: STARFLEETOP 0x0048ff3c
tESGPanel::tESGPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d170;
	g_00917cdc->vfunction6( weapon );
	field_04 = weapon;
	if( weapon->vfunction64() )
	{
		((tESG2 *)weapon)->vfunction150();
		SetRadius( ((tESG2 *)weapon)->vfunction151() + 1 );
	}
	else
		SetRadius( 5 );
}

// HYPOTHESIS: a free function that returns its argument; the pointer type is a guess.
// FUNCTION: STARFLEETOP 0x0048ffc9
void* fn_0048ffc9(void* p)
{
    return p;
}
