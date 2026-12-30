// Unit:      unsorted/tTextSegment.cpp
// Functions: 0x0068caf0 to 0x0068d110, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define THTMLSEGMENT_INLINE_CONSTRUCTOR 1
#define TUNIFONT_DTOR_OUT_OF_LINE	// MATCH-ONLY: see Tiger/tUniFont.h
// MATCH-ONLY: here VC6 writes out the epilogue at each return in the first function of the file,
// and shares one in the later ones, as the original's 0x0068caf0 and 0x0068cdc0 do. The stream
// initializer that this header defines is compiled before them.
#include <iostream>
#include "Tiger/tUniFont.h"
#include "unsorted/tSurface.h"
#include "unsorted/tTextSegment.h"
#include "unsorted/tTextLine.h"	// fn_0068bb30_State

extern unsigned short g_00883626;	// HYPOTHESIS: the character whose height is the font's
extern bool g_00883629;	// HYPOTHESIS: set, a text's background is drawn

unsigned long fn_0068baa0( tUniFont *font );
int fn_00692d40( const unsigned short *text, int font );	// HYPOTHESIS: the width of a text in a font

// Breaks the text at the last space before the width, or at the last space of all when there is
// no width: the part before it goes to a new segment, which is returned, and this one keeps the
// rest.
// HYPOTHESIS: the second search is a loop like vfunction6's, whose width test always holds here;
// the compiler drops both but keeps the loop's place for "return 0" (0x0068cce2).
// FUNCTION: STARFLEETOP 0x0068caf0
tTextSegment *tTextSegment::vfunction5( int width, bool *broken )
{
	tTextSegment *result = 0;
	int length = field_44.mStrLen();
	int last = length - 1;
	int pos;
	if ( width > 0 )
	{
		int x = 0;
		tUniFont font( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
		font.mSetFontID( field_38 & 0xffffff );
		unsigned short *text = field_44.mWideStr();
		int i = 0;
		pos = -1;
		for ( ; text; text++, i++ )
		{
			const tCharInfo *info = font.mGetCharInfo( *text );
			if ( info )
				x += info->field_4;
			if ( *text == ' ' )
				pos = i;
			if ( x > width )
				break;
		}
		if ( pos < 0 )
		{
			*broken = false;
			return 0;
		}
		if ( pos > 0 )
		{
			result = new tTextSegment;
			result->vfunction2( (int)&field_38, field_04 );
			if ( field_08.mStrLen() )
				result->field_08 = field_08;
			result->field_44 = field_44.substr( 0, pos );
			result->fn_0068c940( (fn_0068bb30_State *)&field_38 );
		}
	}
	else
	{
		for ( pos = field_44.rfind( " ", last ); pos != 0; pos = field_44.rfind( " ", pos ) )
		{
			if ( pos < 0 )
			{
				*broken = false;
				return 0;
			}
			tString part = field_44.substr( 0, pos );
			if ( width <= 0 )
			{
				result = new tTextSegment;
				result->vfunction2( (int)&field_38, field_04 );
				if ( field_08.mStrLen() )
					result->field_08 = field_08;
				result->field_44 = part;
				result->fn_0068c940( (fn_0068bb30_State *)&field_38 );
				break;
			}
		}
	}
	field_44 = field_44.substr( pos + 1, length - pos );
	fn_0068c940( (fn_0068bb30_State *)&field_38 );
	*broken = true;
	return result;
}

// Breaks the text at the first space past the width: the part before it goes to a new segment,
// which is returned, and this one keeps the rest.
// FUNCTION: STARFLEETOP 0x0068cdc0
tTextSegment *tTextSegment::vfunction6( int width, bool *broken )
{
	tTextSegment *result = 0;
	int length = field_44.mStrLen();
	int pos;
	for ( pos = field_44.find( " ", 0 ); pos != length - 1; pos = field_44.find( " ", pos ) )
	{
		if ( pos < 0 )
		{
			*broken = false;
			return 0;
		}
		tString part = field_44.substr( 0, pos );
		if ( width <= 0 || fn_00692d40( part.mWideStr(), field_38 & 0xffffff ) >= width )
		{
			result = new tTextSegment;
			result->vfunction2( (int)&field_38, field_04 );
			if ( field_08.mStrLen() )
				result->field_08 = field_08;
			result->field_44 = part;
			result->fn_0068c940( (fn_0068bb30_State *)&field_38 );
			break;
		}
		pos++;
	}
	field_44 = field_44.substr( pos + 1, length - pos );
	fn_0068c940( (fn_0068bb30_State *)&field_38 );
	*broken = true;
	return result;
}

// FUNCTION: STARFLEETOP 0x0068cf80
void tTextSegment::vfunction3( tSurface *surface, tPoint *point, const tRect *area )
{
	int y = point->y;
	int top = y - field_36;
	unsigned int underline = field_38 & 0x80000000;
	short left = point->x;
	int x = left;
	y++;
	tRect rect( left, top, left + field_32, top + field_34 );
	if ( g_00883629 && field_40 )
	{
		unsigned int back = field_40;
		if ( !( back & 0x80000000 ) )
			back &= 0xff;
		surface->fn_006755b0( (unsigned short)back, &rect, area, 0, 1, 0 );
	}
	unsigned int color = field_3c;
	if ( !( color & 0x80000000 ) )
		color &= 0xff;
	int front = (unsigned short)color;
	int font = ( field_38 & 0xffffff ) | 0x1000000;
	surface->fn_00692950( &rect, front, font, field_44.mWideStr(), area );
	point->x += field_32;
	if ( underline )
		surface->fn_006757f0( front, x, y, point->x, y, 1, area );
}

// FUNCTION: STARFLEETOP 0x0068d0a0
tTextSegment::tTextSegment()
	: field_38( 0x1010a ), field_40( 0 )
{
}

// FUNCTION: STARFLEETOP 0x0068d110
void tTextSegment::vfunction2( int a, short b )
{
	const fn_0068bb30_State *state = (const fn_0068bb30_State *)a;
	tUniFont font( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	font.mSetFontID( state->field_00 & 0xffffff );
	*(fn_0068bb30_State *)&field_38 = *state;
	field_34 = font.mGetFontHeight( g_00883626 );
	field_36 = fn_0068baa0( &font );
	field_04 = b;
}
