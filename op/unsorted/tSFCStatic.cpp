// Unit:      unsorted/tSFCStatic.cpp
// Functions: 0x004cc162 to 0x004cc59e, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>

#include "unsorted/tSFCStatic.h"
#include "unsorted/tListBox_Base.h"	// fn_005381a3, c_00c68c24_Object

// FUNCTION: STARFLEETOP 0x004cc162
// FUNCTION: STARFLEETOP 0x004cc17e
tSFCStatic::~tSFCStatic()
{
	if ( field_a0 )
		operator delete( field_a0 );
	if ( field_b0 )
	{
		field_b0->vfunction12();
		field_b0 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x004cc212
void tSFCStatic::vfunction8( const tRect *area )
{
	if ( field_b0 && field_a0 && field_a4 )
	{
		RECT clip;
		clip.left = field_34.left;
		clip.top = field_34.top;
		clip.right = field_34.right;
		clip.bottom = field_34.bottom;
		if ( area )
		{
			if ( clip.left < area->left )
				clip.left = area->left;
			if ( clip.top < area->top )
				clip.top = area->top;
			if ( clip.right > area->right )
				clip.right = area->right;
			if ( clip.bottom > area->bottom )
				clip.bottom = area->bottom;
		}
		if ( clip.left < clip.right && clip.top < clip.bottom )
		{
			int target = g_p00c68c24->fn_00673840();
			fn_005381a3( target, field_b0, field_34.mWidth(), field_34.left, field_34.top, field_ac,
				field_b4, 4, field_a0, field_a4, &clip, 0, 1 );
		}
	}
}
