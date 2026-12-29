// Unit:      unsorted/nAsyncShipProcedures__tInitialize_00588205.cpp
// Functions: 0x00588205 to 0x00588584, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string>
#include <vector>
#include "unsorted/tSpecEntry.h"
#include "unsorted/tFighterSpecEntry.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Settings.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0054f181_owner.h"
#include "unsorted/fn_0058eab0_owner.h"
#include "unsorted/fn_0058edf6_owner.h"
#include "unsorted/fn_0058ee60_owner.h"
#include "unsorted/nAsyncShipProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tCampaignInfoRequest.h"
#include "unsorted/nStoredProcedureArguments__tRegisterForTurnBreakRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tRelay.h"

// HYPOTHESIS: fn_005d481f returns the server settings; name not known.
tSettings* fn_005d481f();

// Defined below; declared before their first use.
template<> std::vector< tSpecEntry >::~vector();
template<> std::vector< tFighterSpecEntry >::~vector();

// HYPOTHESIS: the callback for the first message: registers the relay with the clock for a turn
// break, with the frequency the settings give.
// HYPOTHESIS: the relay's slot 8 returns the address of its tUniqueName at +0x7c.
// MATCH-ONLY: the cast to tThreadPool reaches the folded 0x00719490 under the name the symbol
// table has.
// FUNCTION: STARFLEETOP 0x00588205
void nAsyncShipProcedures::tInitialize::fn_00588205( const nDataStore::tBuffer* buffer )
{
	fn_00719050();

	long turnFrequency;
	fn_005d481f()->GetValue( "Ship/General/TurnFrequency", &turnFrequency );

	nStoredProcedureArguments::tRegisterForTurnBreakRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 1 ), *(const nSwitch::tUniqueName*)( (tRelay*)field_44 )->fn_slot8(), turnFrequency );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetClockRelayAddress().Get(), 2, &request );
}

// HYPOTHESIS: the callback for the turn break's response: sets the relay's clock, takes the ship
// and fighter entries that are new by then (it does nothing with them), and asks the database for
// the campaign info.
// MATCH-ONLY: the casts name the relay's functions, and the getter of the response's time, on the
// placeholder classes they are claimed on, and the entries' vectors as those functions take them.
// FUNCTION: STARFLEETOP 0x00588302
void nAsyncShipProcedures::tInitialize::fn_00588302( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRegisterForTurnBreakRequest::tRegisterForTurnBreakResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	( (fn_0058eab0_owner*)field_44 )->fn_0058e9e7( ( (const fn_0054f181_owner&)response ).fn_0054f181() );
	( (fn_0058eab0_owner*)field_44 )->fn_0058ed28();

	std::vector< tSpecEntry > specs;
	std::vector< tFighterSpecEntry > fighterSpecs;
	( (fn_0058edf6_owner*)field_44 )->fn_0058edf6( (std::vector< fn_0058caac_elem* >*)&specs );
	( (fn_0058ee60_owner*)field_44 )->fn_0058ee60( (std::vector< fn_0058cb98_elem* >*)&fighterSpecs );

	nStoredProcedureArguments::tCampaignInfoRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 2 ) );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x40, &request );
}

// HYPOTHESIS: the callback for the campaign info: a member of the procedure, not the response's
// constructor the analysis names. It stores a number of the campaign's in the relay, then
// registers the relay with the switch.
// MATCH-ONLY: 0x0058ea89 is claimed on fn_0058eab0_owner, which has the relay's layout.
// FUNCTION: STARFLEETOP 0x00588482
void nAsyncShipProcedures::tInitialize::fn_00588482( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	nStoredProcedureArguments::tCampaignInfoRequest::tCampaignInfoResponse response;
	input >> response;

	fn_00719050();

	( (fn_0058eab0_owner*)field_44 )->fn_0058ea89( response.m_10.m_bc );
	( (tRelay*)field_44 )->fn_slot7();
}

// HYPOTHESIS: the 0x304-byte elements with a virtual destructor are tSpecEntry.
// FUNCTION: STARFLEETOP 0x0058854c
template<> std::vector< tSpecEntry >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// HYPOTHESIS: the 0x138-byte elements with a virtual destructor are tFighterSpecEntry.
// FUNCTION: STARFLEETOP 0x00588584
template<> std::vector< tFighterSpecEntry >::~vector()
{
	_Destroy( _First, _Last );
	allocator.deallocate( _First, _End - _First );
	_First = 0, _Last = 0, _End = 0;
}

// MATCH-ONLY: never called; makes VC6 emit the destructors above.
void fn_0058854c_use( std::vector< tSpecEntry >* entries )
{
	entries->~vector();
}

void fn_00588584_use( std::vector< tFighterSpecEntry >* entries )
{
	entries->~vector();
}
