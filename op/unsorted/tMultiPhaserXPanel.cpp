//	tMultiPhaserXPanel.cpp: tMultiPhaserXPanel.
// Evidence:  the exe's RTTI name for the class (original file unknown)

#include "unsorted/tMultiplePanel.h"
#include "unsorted/tBaseWeapon.h"

// Defined in unsorted/fn_004D3143.cpp; reads the value of a named radio in a group.
long fn_004d3551( long arg1, long arg2 );

class tMultiPhaserXPanel : public tMultiplePanel
{
public:
	virtual void vfunction5( int *p );					// slot 4
};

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
