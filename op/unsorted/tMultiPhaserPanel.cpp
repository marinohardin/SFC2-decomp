//	tMultiPhaserPanel.cpp: tMultiPhaserPanel, the area 6 panel of several phasers.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/fn_004D3143.h"
#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/tObject_0040ce21.h"

// HYPOTHESIS: points at "A6_PHASER", the panel's name.
extern const char *g_0084d15c;

#include "unsorted/tMultiPhaserPanel.h"







// FUNCTION: STARFLEETOP 0x004945e4
void tMultiPhaserPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d15c;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
		mode = pWeapon->vfunction64() ? 2 : 1;
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other = pWeapon->vfunction64() ? 2 : 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PHASER", "PhaserRadio", mode );
	static tObject_0040ce21 marker( "A6 multi phaser" );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049467c _$E3

// The next weapon of types 0x2c to 0x32, giving up after 101 tries.
// FUNCTION: STARFLEETOP 0x0049467d
tBaseWeapon *tMultiPhaserPanel::vfunction9( int n )
{
	int tries = 0;
	tBaseWeapon *pWeapon = 0;
	while ( !pWeapon )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( !pWeapon )
			return 0;
		int type = pWeapon->vfunction13();
		if ( type < 0x2c || type > 0x32 )
			pWeapon = 0;
		if ( ++tries > 100 )
			break;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x004946be
void tMultiPhaserPanel::vfunction5( int *p )
{
	if ( *p == 0x100a6 )
	{
		tBaseWeapon *pWeapon = 0;
		// The radio's values start at 1.
		int mode = fn_004d3551( (long)"A6_PHASER", (long)"PhaserRadio" ) - 1;
		switch ( mode )
		{
		case 0:
			while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
				pWeapon->vfunction63();
			{
				static tObject_0040ce21 offline( "A6 multi phaser offline" );
			}
			break;
		case 1:
			while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
			{
				pWeapon->vfunction62();
				vfunction2( 1 );
			}
			{
				static tObject_0040ce21 online( "A6 multi phaser online" );
			}
			break;
		}
	}
}

// The exit destructor of `online`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049478a _$E6

// The exit destructor of `offline`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x0049478b _$E5
