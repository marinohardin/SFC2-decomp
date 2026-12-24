// Unit:      unsorted/tMetaSpecLoader__tCreateShipParams.cpp
// Functions: 0x0058b2a2 to 0x0058b34d, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#define DATASTORE_OUT_OF_LINE_READ_INT32U	// the copy at 0x00535998
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tMetaSpecLoader.h"

// FUNCTION: STARFLEETOP 0x0058b2a2
tMetaSpecLoader::tCreateShipParams::tCreateShipParams()
	: field_0c(0),
	field_10(0),
	field_14(3),
	field_18(3),
	field_1c(0),
	field_20(0)
{
}

// HYPOTHESIS: the parameter types; the last two are stored in the reverse of their order.
// FUNCTION: STARFLEETOP 0x0058b2ce
tMetaSpecLoader::tCreateShipParams::tCreateShipParams(int32u a1, int32u a2, int32u a3, int32u a4, int32u a5, int32u a6)
	: field_0c(a1),
	field_10(a2),
	field_14(a3),
	field_18(a4),
	field_1c(a6),
	field_20(a5)
{
}

// FUNCTION: STARFLEETOP 0x0058b30c
void tMetaSpecLoader::tCreateShipParams::StreamOut(nDataStore::tOutput& output) const
{
	// HYPOTHESIS: unsigned fields; the unsigned writes were folded into 0x00535919.
	output << field_0c << field_10 << field_14 << field_18 << field_1c << field_20;
}

// FUNCTION: STARFLEETOP 0x0058b34d
void tMetaSpecLoader::tCreateShipParams::StreamIn(nDataStore::tInput& input)
{
	input >> field_0c >> field_10 >> field_14 >> field_18 >> field_1c >> field_20;
}
