// Unit:      unsorted/fn_00451380.cpp
// Functions: 0x00451380 to 0x0045147a, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_BUFFER_GET
#define DATASTORE_OUT_OF_LINE_BUFFER_READ	// MATCH-ONLY: no unit defines tBuffer::Read (0x00428313) yet; a consumer keeps the original code until one does
#include "Common/DataStore/DataStoreInput.h"

namespace nDataStore {
// MATCH-ONLY: operator>>( double& ) is declared inline in Common/DataStore, so the compiler emits its
// out-of-line copy (0x00451380) only for a use it cannot inline; this pointer is that use.
tInput& (tInput::*gEmitInputReadDouble)( double& ) = &tInput::operator>>;

// FUNCTION: STARFLEETOP 0x00451380
tInput& tInput::operator>>( double& value )
{
	Read( (byte*)&value, sizeof( value ) );

	return *this;
}
}
