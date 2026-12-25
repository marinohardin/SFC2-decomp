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

// Vftable 0x007b87e4, ten slots. HYPOTHESIS: the member types and the slots' argument types
// (unsorted/tHTMLLine.h).
class tTextLine : public tHTMLLine
{
public:
	virtual ~tTextLine();
	virtual void vfunction4( int a );	// 0x0068ef10
	virtual void vfunction5( int a, tPoint *point, int c, int d );	// 0x0068c260
	virtual short vfunction6( int a );	// 0x0068c7e0
	virtual int vfunction7( int a );	// 0x0068c890
	virtual void vfunction8( int a );	// 0x0068bb10
	virtual void vfunction9( int a, int b, tString &c );	// 0x0068bfd0
	virtual void vfunction10( std::vector<tHTMLLine*> *lines, int b );	// 0x0068c4a0
	tTextLine *fn_0068bb90( unsigned char flags );
	void fn_0068bc40( int a, int b );
	void fn_0068bdb0( tTextSegment *segment, int b );	// HYPOTHESIS: appends the segment

	char pad_04[0x10 - 0x04];
	// HYPOTHESIS: the line's segments, which it owns; the last one is used as a tTextSegment.
	std::vector<tTextSegment *> field_10;
};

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
