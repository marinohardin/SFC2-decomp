// Unit:      unsorted/nAsyncScoreProcedures__tTurnBreak.cpp
// Functions: 0x005a27a9 to 0x005a2884, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncScoreProcedures__tTurnBreak.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_0054f4d9_owner.h"
#include "unsorted/tCurrentTime.h"
#include "Meta/Servers/Economy/AsyncEconomyProcedures/tEconomyRelayS.h"

// FUNCTION: STARFLEETOP 0x005a27a9
// FUNCTION: STARFLEETOP 0x005a27c5
nAsyncScoreProcedures::tTurnBreak::~tTurnBreak()
{
}

// FUNCTION: STARFLEETOP 0x005a2818
void nAsyncScoreProcedures::tTurnBreak::fn_005a2818( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	// HYPOTHESIS: 0x0055e60f and 0x0055f269 are folded accessors (the announcement's clock and its
	// turn), and 0x005a2b23 is the relay's setter, claimed under tEconomyRelayS.
	reinterpret_cast<tEconomyRelayS*>( field_44 )->fn_005a2b23( reinterpret_cast<tCurrentTime*>( reinterpret_cast<c_00427db2*>( &field_48 )->fn_0055e60f() )->fn_0055f269() );
}

// MATCH-ONLY: the cast names the class 0x0054f4d9 is claimed on.
// FUNCTION: STARFLEETOP 0x005a2884
void nAsyncScoreProcedures::tTurnBreak::vfunction5()
{
	( (fn_0054f4d9_owner*)&field_48 )->fn_0054f4d9();
}
