//	tMultiPhaserBPanel.cpp: tMultiPhaserBPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_0040ce21.h"

long fn_004d3551( long arg1, long arg2 );

// The panel's name, a pointer to a string.
extern const char *g_0084d1a4;

#include "unsorted/tMultiPhaserBPanel.h"









// FUNCTION: STARFLEETOP 0x00494fba
void tMultiPhaserBPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d1a4;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = pWeapon->vfunction64() ? 2 : 1;
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other = pWeapon->vfunction64() ? 2 : 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PHASERB", "PhaserBRadio", mode );
	static tObject_0040ce21 marker( "A6 multi phaser" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x00495052 _$E3

// FUNCTION: STARFLEETOP 0x00495053
tBaseWeapon *tMultiPhaserBPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	int tries = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		if ( pWeapon->vfunction13() != 0x1a )
			pWeapon = 0;
		if ( ++tries > 100 )
			break;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x0049508f
void tMultiPhaserBPanel::vfunction5( int *p )
{
	if( *p != 0x100ae )
		return;
	int mode = fn_004d3551( (long)"A6_PHASERB", (long)"PhaserBRadio" ) - 1;
	tBaseWeapon *pWeapon = 0;
	switch( mode )
	{
	case 0:
		{
			while( (pWeapon = vfunction9( (int)pWeapon )) != 0 )
				pWeapon->vfunction63();
			static tObject_0040ce21 marker( "A6 multi phaserB offline" );
		}
		break;
	case 1:
		{
			while( (pWeapon = vfunction9( (int)pWeapon )) != 0 )
			{
				pWeapon->vfunction62();
				vfunction2( 1 );
			}
			static tObject_0040ce21 marker( "A6 multi phaserB online" );
		}
		break;
	}
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049515b _$E6

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049515c _$E5

// FUNCTION: STARFLEETOP 0x0049515d
void tMultiPhaserBPanel::vfunction7()
{
	fn_004d3340( "A6_PhaserB_Gauge_2" );
	fn_004d3340( "A6_PhaserB_Gauge_3" );
	fn_004d3340( "A6_PhaserB_Gauge_4" );
}
