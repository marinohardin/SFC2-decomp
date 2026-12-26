// Unit:      unsorted/tQuickTipMgr_SFC.cpp
// Functions: 0x004c79ca to 0x004c7a14, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tQuickTipMgr_SFC.h"
#include "unsorted/fn_0046b742_Owner.h"

// FUNCTION: STARFLEETOP 0x004c79ca
void tQuickTipMgr_SFC::vfunction3()
{
	vfunction4();
	if ( field_4 )
	{
		delete field_4;
		field_4 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004c79e6
void tQuickTipMgr_SFC::fn_004c79e6()
{
	field_4 = 0;
}

// FUNCTION: STARFLEETOP 0x004c79eb
tQuickTipMgr_SFC::tQuickTipMgr_SFC()
{
	field_4 = 0;
}

// FUNCTION: STARFLEETOP 0x004c79f8
// FUNCTION: STARFLEETOP 0x004c7a14
tQuickTipMgr_SFC::~tQuickTipMgr_SFC()
{
	vfunction3();
}

// The destructor above stores the base's vftable, which emits its deleting destructor here.
// FUNCTION: STARFLEETOP 0x004c7a4e ??_GtQuickTipMgr_Base@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x004c7a85
bool tQuickTipMgr_SFC::vfunction5( tString *text, int x, int y )
{
	if ( text && text->mStrLen() > 0 && (*text)[ 0 ] )
	{
		fn_0046b742_Owner *stage = g_00c690d0;
		if ( stage )
		{
			if ( !field_4 )
				field_4 = new tQuickTipText( this );
			if ( field_4 )
			{
				stage->vfunction5( field_4 );
				field_4->fn_004c7732( text, x, y );
				return true;
			}
		}
	}
	return false;
}
