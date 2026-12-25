// Unit:      unsorted/nSwitch__tAssignCentralDirectoryID.cpp
// Functions: 0x00725e10 to 0x00726010, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32s write
#define DATASTORE_BUFFER_READ_LINE	// MATCH-ONLY: StreamIn's inlined read throws with the original's line
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tAssignCentralDirectoryID.h"

// FUNCTION: STARFLEETOP 0x00725e10
void nSwitch::tAssignCentralDirectoryID::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_10;
}

// FUNCTION: STARFLEETOP 0x00726010
void nSwitch::tAssignCentralDirectoryID::StreamIn( nDataStore::tInput& input )
{
	input >> (int32u&)field_0c >> field_10;
}
