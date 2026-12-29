// Unit:      unsorted/nAsyncNewsProcedures__tInitialize_005A5677.cpp
// Functions: 0x005a5677 to 0x005a5774, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/DataHandler.h"
#include "unsorted/nAsyncNewsProcedures__tInitialize.h"
#include "Common/Settings.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/tObject_005d27f1.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// Registers the relay for the turn break, with the turn frequency from the server settings.
// HYPOTHESIS: the relay is a data handler; slot 8 returns the address of its unique name.
// MATCH-ONLY: the cast to tThreadPool reaches a folded getter under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005a5677
void nAsyncNewsProcedures::tInitialize::fn_005a5677( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	long turnFrequency;
	fn_005d481f()->GetValue( "News/General/TurnFrequency", &turnFrequency );

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), *(const nSwitch::tUniqueName*)reinterpret_cast<nSwitch::tDataHandler*>( fRelay )->fn_slot8(), turnFrequency );
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetClockRelayAddress().Get(), 2, &request );
}

// HYPOTHESIS: the relay is a data handler; slot 7 registers its name with the switch and returns
// its address, which this callback drops.
// FUNCTION: STARFLEETOP 0x005a5774
void nAsyncNewsProcedures::tInitialize::fn_005a5774( const nDataStore::tBuffer* buffer )
{
	reinterpret_cast<nSwitch::tDataHandler*>( fRelay )->fn_slot7();
}
