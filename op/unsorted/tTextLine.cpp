// Unit:      unsorted/tTextLine.cpp
// Functions: 0x0068bb10 to 0x0068c890, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// HYPOTHESIS: only what the deleting destructor needs is declared; the layout is not recovered.
class tTextLine
{
public:
	virtual ~tTextLine();
	tTextLine *fn_0068bb90( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068bb90
tTextLine *tTextLine::fn_0068bb90( unsigned char flags )
{
	this->tTextLine::~tTextLine();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
