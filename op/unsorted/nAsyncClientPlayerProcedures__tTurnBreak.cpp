// Unit:      unsorted/nAsyncClientPlayerProcedures__tTurnBreak.cpp
// Functions: 0x005fe5e5 to 0x005fe6d1, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncClientPlayerProcedures__tTurnBreak.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_0054f4d9_owner.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/c_00546027.h"
#include "unsorted/tPlayerInfoPanel.h"

// FUNCTION: STARFLEETOP 0x005fe5e5
// FUNCTION: STARFLEETOP 0x005fe601
nAsyncClientPlayerProcedures::tTurnBreak::~tTurnBreak()
{
}

// FUNCTION: STARFLEETOP 0x005fe654
void nAsyncClientPlayerProcedures::tTurnBreak::fn_005fe654( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kTurnBreak (Player)" << nLog::report;
	nDataStore::tInput input( buffer );
	input >> field_48;
	fn_00719050();
	// HYPOTHESIS: the object at +0x48 is one 0x0055e60f is a member of, and the relay is the panel.
	( (tPlayerInfoPanel*)field_44 )->fn_005fed42( reinterpret_cast<c_00427db2*>( &field_48 )->fn_0055e60f() );
}

// FUNCTION: STARFLEETOP 0x005fe6d1
void nAsyncClientPlayerProcedures::tTurnBreak::vfunction5()
{
	nLog::debug << "ZACH: tPlayerInfoPanel done with turn" << nLog::report;
	// HYPOTHESIS: the object at +0x48 is one 0x0054f4d9 is a member of.
	( (fn_0054f4d9_owner*)&field_48 )->fn_0054f4d9();
}
