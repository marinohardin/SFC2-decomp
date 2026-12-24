// Unit:      unsorted/fn_00698000.cpp
// Functions: 0x00698480 to 0x00698a90, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tControl.h"

// HYPOTHESIS: only what the deleting destructor needs; the rest of the class is not declared.
class tTextEdit : public tControl
{
public:
	virtual ~tTextEdit();
	void *scalar_deleting_destructor( unsigned char flags );
};

// MATCH-ONLY: spells out the compiler-generated deleting destructor, so that the destructor
// is not defined here.
// FUNCTION: STARFLEETOP 0x00698560
void *tTextEdit::scalar_deleting_destructor( unsigned char flags )
{
	this->tTextEdit::~tTextEdit();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}
