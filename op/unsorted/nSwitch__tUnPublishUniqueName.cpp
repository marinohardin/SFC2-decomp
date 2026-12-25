// Unit:      unsorted/nSwitch__tUnPublishUniqueName.cpp
// Functions: 0x0072ec40 to 0x0072ed90, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

#include "unsorted/nSwitch__tUnPublishUniqueName.h"

// The destructor is implicit: it stores no vtable pointer, so the class declares none.
// FUNCTION: STARFLEETOP 0x00723a50 ??1tUnPublishUniqueName@nSwitch@@UAE@XZ

// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
// FUNCTION: STARFLEETOP 0x0072ecb0
nSwitch::tUnPublishUniqueName* nSwitch::tUnPublishUniqueName::scalar_deleting_destructor( unsigned char flags )
{
	this->tUnPublishUniqueName::~tUnPublishUniqueName();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
