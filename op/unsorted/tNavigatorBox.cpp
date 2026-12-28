// Unit:      unsorted/tNavigatorBox.cpp
// Functions: 0x006875a0 to 0x006875d0, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// The class is in unsorted/tNavigatorBox.h; empty lines keep the line numbers.
#include "unsorted/tNavigatorBox.h"

extern unsigned char g_00c6936c;	// HYPOTHESIS: only its address is used

// FUNCTION: STARFLEETOP 0x006875a0
void *tNavigatorBox::vfunction41()
{
	return &g_00c6936c;
}

// MATCH-ONLY: 0x006875d0 expands this, which another unit defines out of line.
inline tControl::~tControl() { fn_00686060(); }

// MATCH-ONLY: spells out the compiler-generated deleting destructor.
// FUNCTION: STARFLEETOP 0x006875b0
tNavigatorBox *tNavigatorBox::scalar_deleting_destructor( unsigned char flags )
{
	this->tNavigatorBox::~tNavigatorBox();
	if ( flags & 1 )
		::operator delete( this );
	return this;
}

// The body is empty in the original: all of it is the compiler's own work.
// FUNCTION: STARFLEETOP 0x006875d0
tNavigatorBox::~tNavigatorBox()
{
}

// The adjustor thunk of the deleting destructor, in the second base's vftable.
// FUNCTION: STARFLEETOP 0x00687830 ??_EtNavigatorBox@@WOE@AEPAXI@Z
