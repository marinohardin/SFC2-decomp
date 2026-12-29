// Unit:      unsorted/nAsyncClientMapProcedures__tTurnBreak_005E16E3.cpp
// Functions: 0x005e16e3 to 0x005e16e3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/Log/LogStream.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/fn_0054f4d9_owner.h"
#include "unsorted/nAsyncClientMapProcedures__tTurnBreak.h"

// FUNCTION: STARFLEETOP 0x005e16e3
void nAsyncClientMapProcedures::tTurnBreak::fn_005e16e3( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kTurnBreak (Map)" << nLog::report;

	nDataStore::tInput input( buffer );
	input >> field_44;

	fn_00719050();

	reinterpret_cast<fn_0054f4d9_owner*>( &field_44 )->fn_0054f4d9();
}
