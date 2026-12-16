// Unit:      unsorted/tDataFactory.cpp
// Functions: 0x005b52bf to 0x005b566b, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tDataFactory.h"

// FUNCTION: STARFLEETOP 0x005b5190
tDataFactory::tDataFactory( const char* param_1 )
	: tGFSection( "" )
{
	fn_005b52db( param_1 );
}

// MATCH-ONLY: the body is empty on purpose; 0x005b52fe (11 bytes) only sets the vtable and calls
// tGFSection's destructor, and both addresses score 100% exact from this definition.
// FUNCTION: STARFLEETOP 0x005b52bf
// MATCH-ONLY: same empty body as above, exact for its own address.
// FUNCTION: STARFLEETOP 0x005b52fe
tDataFactory::~tDataFactory()
{
}

// FUNCTION: STARFLEETOP 0x005b566b
void tDataFactory::WriteStream( std::ostream* stream, std::string prefix )
{
	if ( stream != 0 )
	{
		tGFSection::WriteStream( stream, prefix );
	}
}
