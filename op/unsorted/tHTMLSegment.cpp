// Unit:      unsorted/tHTMLSegment.cpp
// Functions: 0x0068ede0 to 0x0068ee10, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// HYPOTHESIS: only what the deleting destructor needs is declared; the layout is not recovered.
class tHTMLSegment
{
public:
	virtual ~tHTMLSegment();
	tHTMLSegment *fn_0068ee10( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068ee10
tHTMLSegment *tHTMLSegment::fn_0068ee10( unsigned char flags )
{
	this->tHTMLSegment::~tHTMLSegment();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
