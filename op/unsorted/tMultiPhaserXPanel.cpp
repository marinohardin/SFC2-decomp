//	tMultiPhaserXPanel.cpp: tMultiPhaserXPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"
#include "unsorted/fn_004D3143.h"

// Defined in unsorted/fn_004D3143.cpp; reads the value of a named radio in a group.
long fn_004d3551( long arg1, long arg2 );

class tMultiPhaserXPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
	virtual void vfunction8();							// slot 7
	virtual tBaseWeapon *vfunction9( int n );			// slot 8
};

// HYPOTHESIS: points at "A6_PHASERX", the panel's name.
extern const char *g_0084d160;

// FUNCTION: STARFLEETOP 0x0049478c
void tMultiPhaserXPanel::vfunction8()
{
	int mode = 0;
	field_08 = g_0084d160;
	tBaseWeapon *pWeapon = vfunction9( 0 );
	if ( pWeapon != 0 )
	{
		if ( pWeapon->vfunction64() )
			mode = pWeapon->vfunction66() == 1 ? 3 : 2;
		else
			mode = 1;
	}
	while ( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 && mode > 0 )
	{
		int other;
		if ( pWeapon->vfunction64() )
			other = pWeapon->vfunction66() == 1 ? 3 : 2;
		else
			other = 1;
		if ( mode != other )
			mode = 0;
	}
	fn_004d3564( "A6_PHASERX", "PhaserXRadio", mode );
}

// FUNCTION: STARFLEETOP 0x00494826
tBaseWeapon *tMultiPhaserXPanel::vfunction9( int n )
{
	tBaseWeapon *pWeapon = 0;
	while ( pWeapon == 0 )
	{
		pWeapon = tMultiplePanel::vfunction9( n );
		if ( pWeapon == 0 )
			return 0;
		if ( pWeapon->vfunction13() != 0x32 )
			pWeapon = 0;
	}
	return pWeapon;
}

// FUNCTION: STARFLEETOP 0x00494858
void tMultiPhaserXPanel::vfunction5( int *p )
{
	if( *p == 0x100a7 )
	{
		tBaseWeapon *pWeapon = 0;
		switch( fn_004d3551( (long)"A6_PHASERX", (long)"PhaserXRadio" ) )
		{
		case 1:
			while( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
				pWeapon->vfunction63();
			break;
		case 2:
			while( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
			{
				pWeapon->vfunction62();
				vfunction2( 2 );
				pWeapon->vfunction65( 0 );
			}
			break;
		case 3:
			while( ( pWeapon = vfunction9( (int)pWeapon ) ) != 0 )
			{
				pWeapon->vfunction62();
				vfunction2( 2 );
				pWeapon->vfunction65( 1 );
			}
			break;
		}
	}
}
