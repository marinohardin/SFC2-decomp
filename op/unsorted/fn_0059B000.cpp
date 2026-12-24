// Unit:      unsorted/fn_0059B000.cpp
// Functions: 0x0059b00e to 0x0059b49e, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_0059af50_owner.h"

// FUNCTION: STARFLEETOP 0x0059b00e
void fn_0059af50_owner::fn_0059b00e( nAsyncCharacterProcedures::tGetFleetData** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetFleetData();
}

// FUNCTION: STARFLEETOP 0x0059b06d
void fn_0059af50_owner::fn_0059b06d( nAsyncCharacterProcedures::tGetCharacterPosition** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetCharacterPosition();
}

// FUNCTION: STARFLEETOP 0x0059b0cc
void fn_0059af50_owner::fn_0059b0cc( nAsyncCharacterProcedures::tGetCharacterShipIDs** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetCharacterShipIDs();
}

// FUNCTION: STARFLEETOP 0x0059b12b
void fn_0059af50_owner::fn_0059b12b( nAsyncCharacterProcedures::tGetCharacterPrestige** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetCharacterPrestige();
}

// FUNCTION: STARFLEETOP 0x0059b18a
void fn_0059af50_owner::fn_0059b18a( nAsyncCharacterProcedures::tGetCharacterOpenBidShipIDs** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetCharacterOpenBidShipIDs();
}

// FUNCTION: STARFLEETOP 0x0059b1e9
void fn_0059af50_owner::fn_0059b1e9( nAsyncCharacterProcedures::tGetCharacterRank** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetCharacterRank();
}

// FUNCTION: STARFLEETOP 0x0059b248
void fn_0059af50_owner::fn_0059b248( nAsyncCharacterProcedures::tGetCharacterMedals** out )
{
	tOptex::tGuard guard( &fAccess );
	*out = new nAsyncCharacterProcedures::tGetCharacterMedals();
}

#include "Switch/Switch.h"
#include "unsorted/tCharacterRelayS.h"

// The class is the relay whose fn_slot4 (0x0059a668) binds message 5 to the procedure that reads
// a tCharacterRequest: the function sends that message to its own address.
// HYPOTHESIS: the member at +0xcc, which tRelay does not recover, is the switch.
// FUNCTION: STARFLEETOP 0x0059b2a7
void tCharacterRelayS::fn_0059b2a7( const std::string& param_1, const std::string& param_2 )
{
	nStoredProcedureArguments::tCharacterRequest request( fMyAddress, 0, param_1, "", "", param_2 );
	( (nSwitch::tSwitch*)field_cc )->fn_00714020( fMyAddress.Get(), 5, &request );
}
