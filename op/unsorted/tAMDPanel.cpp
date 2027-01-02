//	tAMDPanel.cpp: tAMDPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tBaseWeapon.h"

#include "unsorted/tArea6Panel.h"
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tPlayerShadow.h"

// The panel's name, a pointer to a string.
extern const char *g_0084d19c;
// HYPOTHESIS: the player object (tActualPlayer, through its base's slots 14 and 15).
extern tPlayerShadow *g_00917cdc;

#include "unsorted/tAMDPanel.h"








// FUNCTION: STARFLEETOP 0x0048fd4e
tAMDPanel::tAMDPanel( tBaseWeapon *weapon )
{
	field_08 = g_0084d19c;
	if( weapon->vfunction13() == 0x12 )
		g_00917cdc->vfunction16( weapon );
	else
		g_00917cdc->vfunction15( weapon );
	field_04 = weapon;
	int mode = weapon->vfunction64() ? 1 : 0;
	vfunction33_result *owner = field_04->vfunction33();
	if( owner->field_86c == 1 )
		mode = 0;
	fn_004d3564( "A6_AMD", "AMDRadio", mode + 1 );
}

// FUNCTION: STARFLEETOP 0x0048fde8
void tAMDPanel::vfunction7()
{
	field_04->vfunction104();
}

// FUNCTION: STARFLEETOP 0x0048fdf3
void tAMDPanel::vfunction5( int *p )
{
	if( *p != 0x1009d )
		return;
	int mode = fn_004d3551( (long)"A6_AMD", (long)"AMDRadio" );
	if( field_04->vfunction33()->field_86c == 1 )
		mode = ( mode == 1 ) + 1;
	switch( mode )
	{
	case 1:
	{
		field_04->vfunction63();
		static tObject_0040ce21 marker( "A6 disruptor offline" );
		break;
	}
	case 2:
	{
		field_04->vfunction62();
		vfunction2( 1 );
		field_04->vfunction65( 0 );
		static tObject_0040ce21 marker( "A6 AMD online" );
		break;
	}
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0048fec0 _$E4

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0048fec1 _$E3
