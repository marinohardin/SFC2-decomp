// Unit:      unsorted/fn_0068D680.cpp
// Functions: 0x0068d680 to 0x0068db60, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tDrawHTML.h"

// FUNCTION: STARFLEETOP 0x0068d680
tDrawHTML::tDrawHTML() : field_98( 0, 0 )
{
	field_2c = 0;
	field_14.mSet( 0, 0, 250, 100 );
	// HYPOTHESIS: the low byte is the font's size.
	field_8c.field_00 &= ~0xff;
	field_8c.field_00 |= 9;
	field_a4 = 0x80000000;
	field_9c = 0x800000ff;
	field_a8 = 0;
}

// FUNCTION: STARFLEETOP 0x0068d7a0
void fn_0068d830_Item::fn_0068d7a0( tSurface *surface, tPoint point, const tRect *area, bool flag )
{
	tPoint p = point;
	for ( std::vector<tHTMLLine *>::iterator it = f_04.begin(); it != f_04.end(); ++it )
	{
		p.x = point.x;
		(*it)->vfunction5( surface, &p, area, flag );
	}
}

// FUNCTION: STARFLEETOP 0x0068d800
void tDrawHTML::fn_0068d800()
{
	for ( std::vector<tHTMLLine *>::iterator it = field_04.begin(); it != field_04.end(); ++it )
		delete *it;
}

// HYPOTHESIS: the parsed page is the tDrawHTML (unsorted/tDrawHTML.h); it takes the size of the
// rectangle given.
// FUNCTION: STARFLEETOP 0x0068d830
void fn_0068d830_Item::fn_0068d830( tRect rect )
{
	int bottom = rect.bottom;
	int top = rect.top;
	int right = rect.right;
	int left = rect.left;
	int height = bottom - top;
	int width = right - left;
	((tDrawHTML *)this)->field_14.mSet( 0, 0, width < 0 ? 0 : width, height < 0 ? 0 : height );
}
