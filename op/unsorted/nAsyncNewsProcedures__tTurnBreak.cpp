// Unit:      unsorted/nAsyncNewsProcedures__tTurnBreak.cpp
// Functions: 0x005a5ae6 to 0x005a5c60, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncNewsProcedures__tTurnBreak.h"
#include "Common/DataStore/DataStoreInput.h"

// FUNCTION: STARFLEETOP 0x005a5ae6
// FUNCTION: STARFLEETOP 0x005a5b02
nAsyncNewsProcedures::tTurnBreak::~tTurnBreak()
{
}

// FUNCTION: STARFLEETOP 0x005a5b55
void nAsyncNewsProcedures::tTurnBreak::fn_005a5b55( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_44;

	fn_00719050();
	fn_005a5baf();
}
