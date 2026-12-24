// Unit:      unsorted/fn_0050A3CD.cpp
// Functions: 0x0050a3cd to 0x0050a66f, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHUDText_SFC.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tListBox_Base.h"	// fn_005381a3
#include "unsorted/tState_Tactical.h"	// fn_004b7f9e_Rect

tBitmapFontEx* fn_005380e3( const char* name );
tBitmapFontEx* fn_005380dd();

namespace tState_Namespace_HUDText
{

// FUNCTION: STARFLEETOP 0x0050a3cd
bool tHUDText_SFC::fn_0050a3cd()
{
	if( !field_28 )
	{
		if( field_2c )
		{
			return true;
		}
		else
		{
			field_2c = fn_005380e3( "Arial8" );
			if( !field_2c )
			{
				field_2c = fn_005380dd();
				if( field_2c )
					field_2c->vfunction10();
			}
			if( field_2c )
			{
				field_28 = false;
				return true;
			}
			else
			{
				field_28 = true;
				return false;
			}
		}
	}
	else
	{
		return false;
	}
}

// HYPOTHESIS: a line keeps its length at +0x4, its text at +0x8, its height at +0xc, its colour
// at +0x10 and that colour in the surface's format at +0x14.
// FUNCTION: STARFLEETOP 0x0050a4d2
long tHUDText_SFC::fn_0050a4d2(tGLSurface* surface, long x, long y, long* line)
{
	const tGLPixFmt& format = surface->mGetPixFmt();
	unsigned long color = format( *(const tGLRgbQuad*)&line[4] );
	line[5] = color;
	const fn_004b7f9e_Rect& area = *(const fn_004b7f9e_Rect*)&field_c;
	fn_004b7f9e_Rect clip;
	area.fn_004b99a4( &clip, (const fn_004b7f9e_Rect*)&surface->mGetBounds() );
	int width = area.right - area.left;
	if( width < 0 )
		width = 0;
	fn_005381a3( (int)surface, field_2c, width, x, y, color, 0, 4, (unsigned short*)line[2], line[1], (RECT*)&clip, 0, 1 );
	return line[3];
}

}
