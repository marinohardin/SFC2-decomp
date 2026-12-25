// Unit:      unsorted/tTextLine.cpp
// Functions: 0x0068bb10 to 0x0068c890, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include <vector>
#include "Tiger/tstring.h"
#define THTMLLINE_INLINE_DESTRUCTOR
#include "unsorted/tHTMLLine.h"
#include "unsorted/tTextSegment.h"

// HYPOTHESIS: two small members of tTextLine with inline constructors, read from the store order
// in 0x0068bb30; their names and member types are not known.
struct fn_0068bb30_Flags
{
	fn_0068bb30_Flags() { field_05 = 0; field_04 = 0; field_00 = 0; field_02 = 0; }

	char field_00;
	short field_02;
	char field_04;
	char field_05;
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
	virtual void vfunction5( int a, tPoint *point, int c, int d );	// 0x0068c260
	virtual short vfunction6( int a );	// 0x0068c7e0
	virtual int vfunction7( const tString &a );	// 0x0068c890
	virtual void vfunction8( int a );	// 0x0068bb10
	virtual void vfunction9( int a, int b, tString &c );	// 0x0068bfd0
	virtual void vfunction10( std::vector<tHTMLLine*> *lines, int b );	// 0x0068c4a0
	tTextLine *fn_0068bb90( unsigned char flags );
	void fn_0068bc40( int a, int b );
	void fn_0068bdb0( tTextSegment *segment, int b );	// HYPOTHESIS: appends the segment

	char field_04;
	short field_06;
	short field_08;
	int field_0c;
	// HYPOTHESIS: the line's segments, which it owns; the last one is used as a tTextSegment.
	std::vector<tTextSegment *> field_10;
	short field_20;
	short field_22;
	fn_0068bb30_Flags field_24;
	fn_0068bb30_State field_2c;
	short field_38;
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

// FUNCTION: STARFLEETOP 0x0068c890
int tTextLine::vfunction7( const tString &a )
{
	for ( std::vector<tTextSegment *>::iterator it = field_10.begin(); it != field_10.end(); ++it )
		if ( (*it)->field_08 == a )
			return 0;
	return -1;
}
