#define DATASTORE_OUT_OF_LINE_BUFFER_GET
// Unit:      unsorted/nSwitch__tUnPublishUniqueName.cpp
// Functions: 0x0072ec40 to 0x0072ed90, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <new>

#include "unsorted/nSwitch__tUnPublishUniqueName.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// The destructor is implicit: it stores no vtable pointer, so the class declares none.
// FUNCTION: STARFLEETOP 0x00723a50 ??1tUnPublishUniqueName@nSwitch@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0072ec40
nSwitch::tUnPublishUniqueName::tUnPublishUniqueName()
{
}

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

// FUNCTION: STARFLEETOP 0x0072ecd0
nSwitch::tUnPublishUniqueName::tUnPublishUniqueName( const tUniqueName& name, const tAddress& address1, const tAddress& address2 )
	: field_0c( name ), field_3c( address1 ), field_84( address2 )
{
}

// FUNCTION: STARFLEETOP 0x0072ed50
void nSwitch::tUnPublishUniqueName::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_3c << field_84;
}

// FUNCTION: STARFLEETOP 0x0072ed90
void nSwitch::tUnPublishUniqueName::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_3c >> field_84;
}
