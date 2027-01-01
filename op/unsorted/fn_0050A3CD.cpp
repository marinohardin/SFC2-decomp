// Unit:      unsorted/fn_0050A3CD.cpp
// Functions: 0x0050a3cd to 0x0050a66f, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tHUDText_SFC.h"
#include "unsorted/fn_0050a2e1_Fields.h"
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

// Adds a line at the end of the list; the line keeps the text, which is freed when no line is made.
// HYPOTHESIS: 0x005381a3 measures the text here: it gets no surface and fills the rectangle.
// FUNCTION: STARFLEETOP 0x0050a552
void tHUDText_SFC::fn_0050a552(long length, short* text, long param_3)
{
	if( fn_0050a3cd() )
	{
		const fn_004b7f9e_Rect& area = *(const fn_004b7f9e_Rect*)&field_c;
		fn_004b7f9e_Rect used;
		int width = area.right - area.left;
		if( width < 0 )
			width = 0;
		fn_005381a3( 0, field_2c, width, field_c, field_10, 0, 0, 4, (unsigned short*)text, length, (RECT*)&area, (int)&used, 0 );
		int extent = used.bottom - used.top;
		int height = ( extent >= 0 ? extent : 0 ) ? ( extent >= 0 ? extent : 0 ) : field_2c->vfunction5();
		fn_0050a2e1_Fields* line = new fn_0050a2e1_Fields( length, (long)text, (const unsigned char*)param_3, height );
		if( !line )
		{
			delete text;
		}
		else
		{
			line->m00 = 0;
			if( !field_4 )
				field_4 = (long)line;
			if( field_8 )
				*(long*)field_8 = (long)line;
			field_8 = (long)line;
		}
	}
}

}

extern tState_Namespace_HUDText::tHUDText_SFC g_00968d70;
extern tState_Namespace_HUDText::tHUDText_SFC g_00968d40;

// HYPOTHESIS: a pointer to a HUD text block, set by an inline constructor; the class's name is not known.
// The original stores it at run time, which a plain pointer given an address would not.
struct g_00968d3c_Ptr
{
	tState_Namespace_HUDText::tHUDText_SFC* m00;

	g_00968d3c_Ptr( tState_Namespace_HUDText::tHUDText_SFC& text ) : m00( &text ) {}
};

// HYPOTHESIS: two pointers to the HUD text blocks; their names are not known.
// FUNCTION: STARFLEETOP 0x0050a6d4
g_00968d3c_Ptr g_00968d3c = g_00968d70;

// FUNCTION: STARFLEETOP 0x0050a6e4
g_00968d3c_Ptr g_00968d38 = g_00968d40;
