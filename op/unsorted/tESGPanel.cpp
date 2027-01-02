// Unit:      unsorted/tESGPanel.cpp
// Functions: 0x0048ff3c to 0x0049003b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tArea6Panel.h"
#include "unsorted/fn_004D3143.h"
#include "unsorted/tESG2.h"
#include "unsorted/tPlayerShadow.h"
#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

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

#include "unsorted/tESGPanel.h"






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

// FUNCTION: STARFLEETOP 0x0048ffce
void tESGPanel::vfunction7()
{
	if( !((tESG2 *)field_04)->vfunction104() )
	{
		fn_004d3340( "esggauge2" );
		static tObject_0040ce21 marker( "A6 ESG" );
	}
	else
	{
		static tObject_0040ce21 marker( "A6 dual ESG" );
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00490039 _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049003a _$E3

// FUNCTION: STARFLEETOP 0x0049003b
void tESGPanel::vfunction5( int *p )
{
	if( *p != 0x1009f )
		return;
	tESG2 *esg = (tESG2 *)field_04;
	int mode = fn_004d3551( (long)"A6_ESG", (long)"ESGRadius" ) - 1;
	if( mode == 4 )
	{
		static tObject_0040ce21 marker( "Blast" );
		esg->vfunction63();
	}
	else
	{
		vfunction2( 2 );
		// HYPOTHESIS: the slot answers a byte; the shared headers type it int.
		if( (char)esg->vfunction64() != true )
			esg->vfunction62();
		esg->vfunction153( mode );
	}
	static tObject_0040ce21 marker( "A6 ESG Radius Radio" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004900fe _$E7

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004900ff _$E6
