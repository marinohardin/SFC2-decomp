// Unit:      unsorted/tTextLine.cpp
// Functions: 0x0068bb10 to 0x0068c890, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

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

// HYPOTHESIS: two small members of tTextLine with inline constructors, read from the store order
// in 0x0068bb30; their names and member types are not known.
struct fn_0068bb30_Flags
{
	fn_0068bb30_Flags() { field_05 = 0; field_04 = 0; field_00 = 0; field_02 = 0; }
	// HYPOTHESIS: an inline member that adds the margins, read from the order in which 0x0068c260
	// subtracts them.
	int fn_0068c260_Margins() const { return field_05 + field_04; }

	unsigned char field_00;	// HYPOTHESIS: the alignment: 1 centres the line, 2 sets it to the right
	short field_02;
	unsigned char field_04;	// HYPOTHESIS: the left margin
	unsigned char field_05;	// HYPOTHESIS: the right margin
};

struct fn_0068bb30_State
{
	fn_0068bb30_State() : field_00( 0x1010a ), field_08( 0 ) {}

	int field_00;
	int field_04;
	int field_08;
};

// Vftable 0x007b87e4, ten slots. HYPOTHESIS: the member types and the slots' argument types
// (unsorted/tHTMLLine.h).
class tTextLine : public tHTMLLine
{
public:
	tTextLine( int a, short b );
	virtual ~tTextLine();
	virtual void vfunction4( int a );	// 0x0068ef10
	virtual void vfunction5( tSurface *surface, tPoint *point, const tRect *area, bool whole );	// 0x0068c260
	virtual short vfunction6( tPoint point );	// 0x0068c7e0
	virtual int vfunction7( const tString &a );	// 0x0068c890
	virtual void vfunction8( int a );	// 0x0068bb10
	virtual void vfunction9( int a, int b, tString &c );	// 0x0068bfd0
	virtual void vfunction10( std::vector<tHTMLLine*> *lines, unsigned int width );	// 0x0068c4a0
	tTextLine *fn_0068bb90( unsigned char flags );
	void fn_0068bc40( int a, int b );
	void fn_0068bd70();	// HYPOTHESIS: measures the line again after its segments changed
	void fn_0068bdb0( tTextSegment *segment, int b );	// HYPOTHESIS: appends the segment
	tTextLine *fn_0068c0f0( int a );	// HYPOTHESIS: makes an empty line with this one's settings

	char field_04;
	unsigned short field_06;	// HYPOTHESIS: the height
	unsigned short field_08;	// HYPOTHESIS: the width of the segments
	int field_0c;
	// HYPOTHESIS: the line's segments, which it owns; the last one is used as a tTextSegment.
	std::vector<tTextSegment *> field_10;
	unsigned short field_20;	// HYPOTHESIS: the base line, from the top
	unsigned short field_22;	// HYPOTHESIS: the width of the page
	fn_0068bb30_Flags field_24;
	fn_0068bb30_State field_2c;
	short field_38;	// HYPOTHESIS: a list item's number; below 0 the item has a square instead
};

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
// (0x0068ed80) and std::copy (0x00687860) that the linker kept by the symbols they are known under.
// The function below names its pointer vectors' members as the unsigned long vector's for the same
// reason; in the original they are the pointer vectors' own.
class fn_0068c4a0_vector : public std::vector<unsigned long>
{
public:
	fn_0068c4a0_vector &operator=( const std::vector<unsigned long> &_X )
	{
		if ( this == &_X )
			;
		else if ( _X.size() <= size() )
		{
			iterator _S = std::copy( _X.begin(), _X.end(), _First );
			_Destroy( _S, _Last );
			_Last = _First + _X.size();
		}
		else if ( _X.size() <= ( (const std::vector< tSmartPtr<tLanguageTag> > *)this )->capacity() )
		{
			const_iterator _S = _X.begin() + size();
			std::copy( (iterator)_X.begin(), (iterator)_S, _First );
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
			(fn_0068c4a0_vector&)field_10 = others;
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
