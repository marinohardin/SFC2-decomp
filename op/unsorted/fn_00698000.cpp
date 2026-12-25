// Unit:      unsorted/fn_00698000.cpp
// Functions: 0x00698480 to 0x00698a90, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>
#include "unsorted/tControl.h"

// The class is in unsorted/tTextEdit.h; empty lines keep the line numbers.
#include "unsorted/tTextEdit.h"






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
