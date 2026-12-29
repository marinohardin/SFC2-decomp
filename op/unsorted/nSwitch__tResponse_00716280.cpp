// Unit:      unsorted/nSwitch__tResponse_00716280.cpp
// Functions: 0x00716280 to 0x00716310, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define EXCEPTION_OUT_OF_LINE_BASE_COPY	// MATCH-ONLY: the base copy constructor in the throw tables is 0x004283d4
#define EXCEPTION_OUT_OF_LINE_BOUNDS_DTOR	// MATCH-ONLY: the destructor in the throw tables is 0x005b3315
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

// FUNCTION: STARFLEETOP 0x00716310
void tResponse::fn_00716310( int32 param_1 )
{
	m_0c = param_1;
}

}
