// Unit:      unsorted/nSwitch__tProxyObjectDirectory.cpp
// Functions: 0x00723f90 to 0x00724d70, 11 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

// The class is in unsorted/nSwitch__tProxyObjectDirectory.h; empty lines keep the line numbers.
#include "unsorted/nSwitch__tProxyObjectDirectory.h"

// FUNCTION: STARFLEETOP 0x00723f90
nSwitch::tProxyObjectDirectory::tProxyObjectDirectory( tDataHandler *owner )
	: tObjectDirectory( owner )
{
}

// FUNCTION: STARFLEETOP 0x00723fc0
// MATCH-ONLY: the scalar deleting destructor is compiler-generated and has no source line, so
// it is written out as a member.
nSwitch::tProxyObjectDirectory* nSwitch::tProxyObjectDirectory::scalar_deleting_destructor( unsigned char flags )
{
	this->tProxyObjectDirectory::~tProxyObjectDirectory();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

// FUNCTION: STARFLEETOP 0x007245b0
void nSwitch::tProxyObjectDirectory::fn_slot11( int32u arg )
{
	tObjectDirectory::fn_slot11( arg );
	fn_slot33();
}
