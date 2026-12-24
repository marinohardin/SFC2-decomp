// Unit:      unsorted/fn_006877D0.cpp
// Functions: 0x006877d0 to 0x00687b60, 16 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tControl.h"
#include "unsorted/tGenericBitmap.h"

// HYPOTHESIS: tSliderThumb is a tControl, and 0x00687a70, which the symbol table lists as
// tControl::~tControl (a name it gives two addresses), is its own destructor.
class tSliderThumb : public tControl
{
public:
	virtual ~tSliderThumb();
	tSliderThumb *fn_00687a50( unsigned char flags );
};

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x006877d0 ??1tGenericBitmap@@UAE@XZ

// MATCH-ONLY: exists only to make this unit emit the destructor above; not a function of the
// original.
void fn_emit_006877d0( tGenericBitmap *p )
{
	p->tGenericBitmap::~tGenericBitmap();
}

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00687a50
tSliderThumb *tSliderThumb::fn_00687a50( unsigned char flags )
{
	this->tSliderThumb::~tSliderThumb();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
