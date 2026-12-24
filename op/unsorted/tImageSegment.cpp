// Unit:      unsorted/tImageSegment.cpp
// Functions: 0x0068d3d0 to 0x0068d610, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

// HYPOTHESIS: only what the deleting destructor needs is declared; the layout is not recovered.
class tImageSegment
{
public:
	virtual ~tImageSegment();
	tImageSegment *fn_0068d3d0( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x0068d3d0
tImageSegment *tImageSegment::fn_0068d3d0( unsigned char flags )
{
	this->tImageSegment::~tImageSegment();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
