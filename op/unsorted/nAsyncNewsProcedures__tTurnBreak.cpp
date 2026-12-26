// Unit:      unsorted/nAsyncNewsProcedures__tTurnBreak.cpp
// Functions: 0x005a5ae6 to 0x005a5c60, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncNewsProcedures__tTurnBreak.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DateAndTime.h"
#include "Common/Exceptions/BaseException.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0054f4d9_owner.h"
#include "unsorted/nStoredProcedureArguments__tKillNewsRequest.h"
#include "unsorted/tAddressMgr.h"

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

// Asks for the news older than ten minutes to be removed.
// MATCH-ONLY: tDateAndTime::GetTime is folded with tBaseException::GetFile (0x006fd600), the name
// the address is claimed under.
// FUNCTION: STARFLEETOP 0x005a5baf
void nAsyncNewsProcedures::tTurnBreak::fn_005a5baf()
{
	tDateAndTime now;
	tNewsStory::tDetailTime time( (long)( (nException::tBaseException*)&now )->tBaseException::GetFile() - 600, 0 );
	nStoredProcedureArguments::tKillNewsRequest request( time );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x3f, &request );
}

// MATCH-ONLY: the cast names the class 0x0054f4d9 is claimed on.
// FUNCTION: STARFLEETOP 0x005a5c60
void nAsyncNewsProcedures::tTurnBreak::vfunction5()
{
	( (fn_0054f4d9_owner*)&field_44 )->fn_0054f4d9();
}
