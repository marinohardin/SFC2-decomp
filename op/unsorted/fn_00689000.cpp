// Unit:      unsorted/fn_00689000.cpp
// Functions: 0x00689030 to 0x00689590, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tControl.h"

// HYPOTHESIS: tNavRect is a tControl, and 0x00689060, which the symbol table lists as
// tControl::~tControl (a name it gives two addresses), is its own destructor.
class tNavRect : public tControl
{
public:
	virtual ~tNavRect();
	tNavRect *fn_00689040( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00689040
tNavRect *tNavRect::fn_00689040( unsigned char flags )
{
	this->tNavRect::~tNavRect();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
