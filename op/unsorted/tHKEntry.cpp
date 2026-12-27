// Unit:      unsorted/tHKEntry.cpp
// Functions: 0x004ccc7d to 0x004ccd50, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHKEntry.h"
#include "unsorted/tSurface.h"

// FUNCTION: STARFLEETOP 0x004ccc9e
// FUNCTION: STARFLEETOP 0x004ccc7d
tHKEntry::~tHKEntry()
{
	if( this == g_00925540 )
		g_00925540 = 0;
}

// FUNCTION: STARFLEETOP 0x004cccba
void tHKEntry::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
	case 3:
		vfunction24( vfunction43() );
		if ( field_bc )
		{
			field_bc = false;
			fn_0045f4c2();
		}
		break;
	case 2:
		vfunction24( tString( "" ) );
		break;
	}
}

// FUNCTION: STARFLEETOP 0x004ccd50
void tHKEntry::vfunction8( const tRect *area )
{
	if ( field_bc )
	{
		tSurface *surface = field_14;
		if ( surface == 0 || area == 0 )
			return;
		tRect clip = field_34;
		clip.mClip( area );
		surface->fn_00675470( 0x1ce7, &clip, 0, 1, 0 );
	}
	tSFCStatic::vfunction8( area );
}

// The adjustor thunk of the deleting destructor, in another base's vftable.
// FUNCTION: STARFLEETOP 0x004ccea4 ??_EtHKEntry@@WHA@AEPAXI@Z
