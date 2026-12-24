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

// vtable 0x007a0524: tArea6Panel's slots 4 and 6 overridden (slot 4 0x0048fdf3).
class tAMDPanel : public tArea6Panel
{
public:
	tAMDPanel( tBaseWeapon *weapon );					// 0x0048fd4e
	virtual void vfunction5( int *p );					// slot 4, 0x0048fdf3
	virtual void vfunction7();							// slot 6
};

// HYPOTHESIS: the same instructions with two registers swapped: the original keeps this in edi
// and the weapon, then the mode, in esi; this build has them the other way round.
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
	if( field_04->vfunction33()->field_86c == 1 )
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
