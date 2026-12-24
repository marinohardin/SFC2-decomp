// Unit:      unsorted/tBasicFileZipNamespace__tBasicFileZip.cpp
// Functions: 0x00628590 to 0x00628590, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Tiger/tbasicfilezip.h"

using tBasicFileZipNamespace::tBasicFileZip;

// MATCH-ONLY: stands in for the compiler-generated scalar deleting destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x00628590
tBasicFileZip* tBasicFileZip::fn_00628590( unsigned int flags )
{
	this->tBasicFileZip::~tBasicFileZip();
	if ( flags & 1 )
		operator delete( this );
	return this;
}
#pragma inline_depth()
