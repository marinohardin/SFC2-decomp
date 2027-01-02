// Unit:      unsorted/tTextLine.cpp
// Functions: 0x0068bb10 to 0x0068c890, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define TPOINT_COPY_DECLARED	// MATCH-ONLY: the copy at 0x004c1d5f is called, never emitted here
#include <stdio.h>
#include <new>
#include <vector>
#include "Common/SmartPtr.h"
#include "unsorted/tLanguageTag.h"
#include "Tiger/tstring.h"
#define THTMLLINE_INLINE_DESTRUCTOR
#include "unsorted/tHTMLLine.h"
#include "unsorted/tTextSegment.h"
#include "unsorted/tSurface.h"

// The classes are in unsorted/tTextLine.h; empty lines keep the line numbers.
#include "unsorted/tTextLine.h"
#define TUNIFONT_DTOR_OUT_OF_LINE	// MATCH-ONLY: see Tiger/tUniFont.h
#include "Tiger/tUniFont.h"
#include "unsorted/tDrawHTML.h"
template<> void std::vector< unsigned long >::insert( iterator _P, size_type _M, const unsigned long& _X );	// 0x0071b780
extern unsigned short g_00883626;	// HYPOTHESIS: the character whose height is the font's

unsigned long fn_0068baa0( tUniFont *font );









































// FUNCTION: STARFLEETOP 0x0068bb10
void tTextLine::vfunction8( int a )
{
	field_24 = *(const fn_0068bb30_Flags *)a;
}

// FUNCTION: STARFLEETOP 0x0068bb30
tTextLine::tTextLine( int a, short b )
	: field_04( 0 )
{
	field_0c = a;
	field_06 = 0;
	field_20 = 0;
	field_08 = 0;
	field_22 = b;
	field_38 = 0;
	field_2c.field_00 = 0;
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x0068bb90
tTextLine *tTextLine::fn_0068bb90( unsigned char flags )
{
	this->tTextLine::~tTextLine();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x0068bbb0
tTextLine::~tTextLine()
{
	for ( std::vector<tTextSegment *>::iterator it = field_10.begin(); it != field_10.end(); ++it )
		delete *it;
}

// Grows the line's height, base line and width for a segment, and the height and base line for a
// text's settings, which the line keeps when it has none yet.
// HYPOTHESIS: a is the address of the segment and b that of the settings (fn_0068bb30_State).
// FUNCTION: STARFLEETOP 0x0068bc40
void tTextLine::fn_0068bc40( int a, int b )
{
	const tTextSegment *segment = (const tTextSegment *)a;
	const fn_0068bb30_State *state = (const fn_0068bb30_State *)b;
	if ( !state && !segment )
		return;
	if ( segment )
	{
		if ( (unsigned short)segment->field_34 > field_06 )
			field_06 = segment->field_34;
		if ( segment->field_36 > field_20 )
			field_20 = segment->field_36;
		field_08 += segment->field_32;
	}
	if ( state )
	{
		tUniFont font( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
		font.mSetFontID( state->field_00 & 0xffffff );
		field_06 = (unsigned short)font.mGetFontHeight( g_00883626 ) > field_06
			? (unsigned short)font.mGetFontHeight( g_00883626 ) : field_06;
		field_20 = (unsigned short)fn_0068baa0( &font ) > field_20
			? (unsigned short)fn_0068baa0( &font ) : field_20;
	}
	if ( field_2c.field_00 == 0 && state )
		field_2c = *state;
}

// FUNCTION: STARFLEETOP 0x0068bd70
void tTextLine::fn_0068bd70()
{
	field_08 = 0;
	field_20 = 0;
	field_06 = 0;
	for ( std::vector<tTextSegment *>::iterator it = field_10.begin(); it != field_10.end(); ++it )
		fn_0068bc40( (int)*it, 0 );
}

// HYPOTHESIS: b is the address of the settings (fn_0068bb30_State), as for fn_0068bc40.
// FUNCTION: STARFLEETOP 0x0068bdb0
tTextLine *tTextLine::fn_0068bdb0( tTextSegment *segment, int b )
{
	if ( segment && ( segment->vfunction4() || field_08 )
		&& field_08 + segment->field_32 > (unsigned short)( field_22 - field_24.fn_0068c260_Margins() ) )
		return fn_0068c0f0( (int)segment );
	fn_0068bc40( (int)segment, b );
	// MATCH-ONLY: the casts name the vector's folded members (0x00675000, 0x0068eda0) by the element
	// type the symbol table knows them under.
	( (std::vector<tCoopThread *> *)&field_10 )->push_back( (tCoopThread *&)segment );
	return 0;
}

// FUNCTION: STARFLEETOP 0x0068bfd0
void tTextLine::vfunction9( int a, int b, tString &c )
{
	fn_0068bc40( 0, a );
	if ( field_10.size() == 0 || field_10.back()->field_32 != 0 )
		fn_0068bdb0( new tTextSegment, a );
	field_10.back()->vfunction2( a, b );
	if ( c.mStrLen() )
	{
		if ( field_10.back()->field_08.mStrLen() )
			fn_0068bdb0( new tTextSegment, a );
		field_10.back()->field_08 = c;
		c = "";
	}
}

// FUNCTION: STARFLEETOP 0x0068c0f0
tTextLine *tTextLine::fn_0068c0f0( int a )
{
	tTextLine *line = new tTextLine( field_0c, field_22 );
	line->vfunction8( (int)&field_24 );
	if ( a )
		line->fn_0068bdb0( (tTextSegment *)a, 0 );
	return line;
}

// HYPOTHESIS: field_0c is the address of the page (tDrawHTML), whose settings and open link a new
// segment takes.
// FUNCTION: STARFLEETOP 0x0068c140
tTextLine *tTextLine::fn_0068c140( unsigned short c, const fn_0068bb30_State *state )
{
	tUniFont font( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	font.mSetFontID( state->field_00 & 0xffffff );
	field_08 += font.mGetCharWidth( c );
	if ( field_10.size() == 0 || !field_10.back()->vfunction4() )
	{
		tTextSegment *segment = new tTextSegment;
		tDrawHTML *page = (tDrawHTML *)field_0c;
		short link = page->field_2c;
		segment->vfunction2( (int)&page->field_8c, link );
		// MATCH-ONLY: the cast names the folded insert (0x0071b780) by its one symbol.
		( (std::vector<unsigned long> *)&field_10 )->push_back( (unsigned long)segment );
	}
	tTextSegment *last = field_10.back();
	last->fn_0068d1c0( c, state );
	return 0;
}

// FUNCTION: STARFLEETOP 0x0068c260
void tTextLine::vfunction5( tSurface *surface, tPoint *point, const tRect *area, bool whole )
{
	int y = point->y;
	if ( area == 0 || ( whole ? y >= area->top && y + field_06 <= area->bottom
		: y + field_06 >= area->top && y <= area->bottom ) )
	{
		int x = point->x;
		point->y += field_20;
		point->x += field_24.field_04;
		if ( field_38 )
		{
			unsigned int color = field_2c.field_04;
			if ( !( color & 0x80000000 ) )
				color &= 0xff;
			int back = (unsigned short)color;
			if ( field_38 < 0 )
			{
				int cx = point->x - 10;
				int cy = point->y - field_20 / 3;
				tRect mark( cx - 2, cy - 2, cx + 2, cy + 2 );
				surface->fn_006755b0( back, &mark, area, 0, 1, 0 );
			}
			else
			{
				int left = point->x - 25;
				char number[12];
				sprintf( number, "%d.", field_38 );
				tString text( number );
				int front = field_2c.field_00 & 0xffffff;
				surface->fn_006927e0( left, y, back, front, text.mWideStr(), area );
			}
		}
		switch ( field_24.field_00 )
		{
			case 1:
				point->x += ( (unsigned short)( field_22 - field_24.fn_0068c260_Margins() ) - field_08 ) / 2;
				break;
			case 2:
				point->x += (unsigned short)( field_22 - field_24.fn_0068c260_Margins() ) - field_08;
				break;
		}
		for ( std::vector<tTextSegment *>::iterator it = field_10.begin(); it != field_10.end(); ++it )
			(*it)->vfunction3( surface, point, area );
		point->x = x;
	}
	point->y = y + field_06;
}

// MATCH-ONLY: the library's vector assignment, written out to name the copies of capacity
// (0x0068ed80) and std::copy (0x00687860) that the linker kept by the symbols they are known under,
// and _Destroy (0x006dfe40), size (0x00677940) and _Ucopy (0x0068eda0) by the element type they are
// claimed with; in the original they are the pointer vectors' own.
class fn_0068c4a0_vector : public std::vector<tCoopThread *>
{
public:
	fn_0068c4a0_vector &operator=( const std::vector<tCoopThread *> &_X )
	{
		if ( this == &_X )
			;
		else if ( _X.size() <= size() )
		{
			iterator _S = (iterator)std::copy( (unsigned long *)_X.begin(), (unsigned long *)_X.end(), (unsigned long *)_First );
			_Destroy( _S, _Last );
			_Last = _First + _X.size();
		}
		else if ( _X.size() <= ( (const std::vector< tSmartPtr<tLanguageTag> > *)this )->capacity() )
		{
			const_iterator _S = _X.begin() + size();
			std::copy( (unsigned long *)_X.begin(), (unsigned long *)_S, (unsigned long *)_First );
			_Ucopy( _S, _X.end(), _Last );
			_Last = _First + _X.size();
		}
		else
		{
			_Destroy( _First, _Last );
			allocator.deallocate( _First, _End - _First );
			_First = allocator.allocate( _X.size(), (void *)0 );
			_Last = _Ucopy( _X.begin(), _X.end(), _First );
			_End = _Last;
		}
		return *this;
	}
};

// Breaks the line at the width: what fits goes to new lines, which are appended to the list before
// this one. As in the original, `last` is not set when no segment before the width can be broken,
// and the test against the end of the list then reads what it held before.
// FUNCTION: STARFLEETOP 0x0068c4a0
void tTextLine::vfunction10( std::vector<tHTMLLine*> *lines, unsigned int width )
{
	while ( (unsigned short)field_24.fn_0068c260_Margins() + field_08 > width )
	{
		bool broken = false;
		unsigned int x = 0;
		std::vector<tTextSegment *>::iterator it;
		for ( it = field_10.begin(); it != field_10.end(); ++it )
		{
			if ( x + (*it)->field_32 > width )
				break;
			x += (*it)->field_32;
		}
		std::vector<tTextSegment *>::iterator rest = it;
		tTextSegment *part = (*it)->vfunction5( width - x, &broken );
		while ( it != field_10.begin() && !broken )
		{
			--it;
			part = (*it)->vfunction5( -1, &broken );
		}
		std::vector<tTextSegment *>::iterator last;
		if ( broken )
			last = it;
		if ( !broken )
		{
			int left = width - x;
			for ( it = rest; it != field_10.end(); ++it )
			{
				part =(*it)->vfunction6( left, &broken );
				if ( broken )
					break;
				left = -1;
			}
		}
		if ( last == field_10.end() )
		{
			fn_0068bd70();
			break;
		}
		last = it;
		tTextLine *line = fn_0068c0f0( 0 );
		for ( it = field_10.begin(); it != last; ++it )
			line->fn_0068bdb0( *it, 0 );
		if ( part )
			line->fn_0068bdb0( part, 0 );
		{
			std::vector<unsigned long> others;
			for ( it = rest; it != field_10.end(); ++it )
				if ( *it != part )
					others.push_back( (unsigned long&)*it );
			(fn_0068c4a0_vector&)field_10 = (std::vector<tCoopThread *>&)others;
			line->fn_0068bd70();
			( (std::vector<unsigned long> *)lines )->push_back( (unsigned long)(tHTMLLine *)line );
		}
		fn_0068bd70();
	}
	( (std::vector<unsigned long> *)lines )->push_back( (unsigned long)(tHTMLLine *)this );
}

// FUNCTION: STARFLEETOP 0x0068c7e0
short tTextLine::vfunction6( tPoint point )
{
	short result = 0;
	short offset = 0;
	switch ( field_24.field_00 )
	{
		case 1:
			offset = ( (unsigned short)( field_22 - field_24.fn_0068c260_Margins() ) - field_08 ) / 2;
			break;
		case 2:
			offset = (unsigned short)( field_22 - field_24.fn_0068c260_Margins() ) - field_08;
			break;
	}
	for ( std::vector<tTextSegment *>::iterator it = field_10.begin(); it != field_10.end(); ++it )
	{
		result = (*it)->fn_0068c8e0( point, field_20, &offset );
		if ( result )
			break;
	}
	return result;
}

// FUNCTION: STARFLEETOP 0x0068c890
int tTextLine::vfunction7( const tString &a )
{
	for ( std::vector<tTextSegment *>::iterator it = field_10.begin(); it != field_10.end(); ++it )
		if ( (*it)->field_08 == a )
			return 0;
	return -1;
}
