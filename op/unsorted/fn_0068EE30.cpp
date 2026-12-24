// Unit:      unsorted/fn_0068EE30.cpp
// Functions: 0x0068ee30 to 0x0068ee50, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// HYPOTHESIS: only what the deleting destructor needs is declared; the layout is not recovered.
class tTextSegment
{
public:
	virtual ~tTextSegment();
	tTextSegment *fn_0068ee30( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068ee30
tTextSegment *tTextSegment::fn_0068ee30( unsigned char flags )
{
	this->tTextSegment::~tTextSegment();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
