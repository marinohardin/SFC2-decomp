// Unit:      unsorted/nSwitch__tAssignCentralDirectoryID.cpp
// Functions: 0x00725e10 to 0x00726010, 2 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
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

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x007260d0
void fn_007260d0()
{
	atexit( fn_004bd431 );
}
