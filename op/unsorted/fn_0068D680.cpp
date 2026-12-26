// Unit:      unsorted/fn_0068D680.cpp
// Functions: 0x0068d680 to 0x0068db60, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TTEXTLINE_NOTHROW_CONSTRUCTOR	// MATCH-ONLY: see unsorted/tTextLine.h
#define THTMLLINE_SHORT_LINK	// MATCH-ONLY: see unsorted/tHTMLLine.h
#define THTMLLINE_COMMON_MEMBERS	// MATCH-ONLY: see unsorted/tHTMLLine.h
#include "unsorted/tDrawHTML.h"
#include "unsorted/tParagraphBreak.h"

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

// FUNCTION: STARFLEETOP 0x0068d880
bool tDrawHTML::fn_0068d880()
{
	bool wanted = true;
	if ( field_04.size() > 1 && ((tTextLine *)field_04.back())->field_08 == 0 )
	{
		if ( field_04[ field_04.size() - 2 ]->vfunction3() )
			wanted = false;
	}
	if ( field_04.size() <= 1 && ((tTextLine *)field_04.back())->field_08 == 0 )
		return false;
	return wanted;
}

// FUNCTION: STARFLEETOP 0x0068d900
void tDrawHTML::fn_0068d900()
{
	tTextLine *line = new tTextLine( (int)this, field_14.mWidth() );
	line->fn_0068bdb0( new tTextSegment, (int)&field_8c );
	// MATCH-ONLY: the cast names the vector's folded members by the element type the symbol table
	// knows them under.
	( (std::vector<tCoopThread *> *)&field_04 )->push_back( (tCoopThread *)line );
	line->vfunction8( (int)&field_84 );
	line->vfunction9( (int)&field_8c, field_2c, field_30 );
}

// FUNCTION: STARFLEETOP 0x0068db40
void tDrawHTML::fn_0068db40( bool force )
{
	if ( force || fn_0068d880() )
		fn_0068d900();
}

// FUNCTION: STARFLEETOP 0x0068db60
void tDrawHTML::fn_0068db60()
{
	if ( fn_0068d880() )
	{
		// MATCH-ONLY: the cast names the vector's folded members, as in 0x0068d900.
		( (std::vector<tCoopThread *> *)&field_04 )->push_back( (tCoopThread *)new tParagraphBreak );
		fn_0068d900();
	}
}
