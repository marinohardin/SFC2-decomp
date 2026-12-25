// Unit:      unsorted/fn_00716280.cpp
// Functions: 0x00716280 to 0x00716310, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define DATASTORE_BUFFER_FILE "..\\Common\\DataStore\\DataStoreBuffer.cpp"	// MATCH-ONLY: the inlined read throws with the original's file and line
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nSwitch__tResponse.h"

namespace nSwitch
{

// FUNCTION: STARFLEETOP 0x00716280
void tResponse::StreamIn( nDataStore::tInput& input )
{
	input.Read( (byte*)&m_0c, sizeof( m_0c ) );
}

}
