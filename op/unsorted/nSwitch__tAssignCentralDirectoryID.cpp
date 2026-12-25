// Unit:      unsorted/nSwitch__tAssignCentralDirectoryID.cpp
// Functions: 0x00725e10 to 0x00726010, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define DATASTORE_INLINE_NUMBER_WRITE	// MATCH-ONLY: StreamOut inlines the int32s write
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tAssignCentralDirectoryID.h"

// FUNCTION: STARFLEETOP 0x00725e10
void nSwitch::tAssignCentralDirectoryID::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_10;
}
