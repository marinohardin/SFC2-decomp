// Unit:      unsorted/tListBox_News_Session.cpp
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <windows.h>

#include "unsorted/tListBox_News.h"
#include "unsorted/c_004bdd0d_Object.h"

// MATCH-ONLY: the four sides are read bottom first, the shape of an inlined call, as in
// tListBox_Base::vfunction44 (0x004c679a). The original's helper is not known.
inline void fn_004bd325_SetRECT( RECT *r, int l, int t, int ri, int b )
{
	r->left = l;
	r->top = t;
	r->right = ri;
	r->bottom = b;
}

extern int g_0091f8b8;

// FUNCTION: STARFLEETOP 0x004bd2f0
// HYPOTHESIS: pads the list with empty entries up to the count at 0x0091f8b8.
void tListBox_News_Session::vfunction66()
{
	if ( field_6C != g_0091f8b8 )
	{
		if ( field_6C < g_0091f8b8 )
		{
			unsigned int count = g_0091f8b8 - field_6C;
			do
			{
				vfunction55( 0, -1, 0, -1 );
			} while ( --count );
		}
	}
	fn_0045f4c2();
}

// FUNCTION: STARFLEETOP 0x004bd325
// HYPOTHESIS: draws one news entry in its own colour, without a trailing newline; false when
// there is no entry or it has no text.
bool tListBox_News_Session::vfunction44( c_tListBox_Base_DrawItem *draw )
{
	// HYPOTHESIS: the object at 0x0091a298 is the first news class; the exe calls the second
	// class's 0x004bdf64 on it, as 0x004bdd0d calls the first class's 0x004bdd67.
	c_004bd805_Entry *entry = ( (c_004bdd0d_Object *)&g_004bd805_Object )->fn_004bdf64( draw->field_08 );
	if ( entry == 0 || entry->text.mStrLen() == 0 )
		return false;

	int color = entry->field_28;
	unsigned short *chars = entry->text.fn_00618920();
	int length = entry->text.mStrLen();
	if ( length && chars[ length - 1 ] == '\n' )
		length--;

	RECT clip;
	fn_004bd325_SetRECT( &clip, draw->field_04->left, draw->field_04->top, draw->field_04->right, draw->field_04->bottom );
	int width = draw->field_0C.right - draw->field_0C.left;
	int target = g_p00c68c24->fn_00673840();
	fn_005381a3( target, field_B0, width, draw->field_0C.left, draw->field_0C.top, color,
		field_B4, 4, chars, length, &clip, 0, 1 );
	return true;
}
