// Unit:      unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest__tGetAuctionShipsResponse.cpp
// Functions: 0x00556797 to 0x00556850, 5 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest.h"
// The classes are in unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest.h; empty lines keep the line numbers.






















#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0055678b _$E17
fn_004bd431_Object g_0055678b_object;

// FUNCTION: STARFLEETOP 0x00556797
nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsResponse::tGetAuctionShipsResponse()
	: tResponse( 0 )
{
}

// MATCH-ONLY: never called; with inlining off it makes VC6 emit the implicit destructor.
typedef nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsResponse fn_005567fc_Response;

#pragma inline_depth(0)
void fn_005567fc_use( fn_005567fc_Response* response )
{
	response->fn_005567fc_Response::~fn_005567fc_Response();
}
#pragma inline_depth()

// FUNCTION: STARFLEETOP 0x005567e0 ??_GtGetAuctionShipsResponse@tGetAuctionShipsRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The destructor is implicit: it stores no vtable pointer.
// FUNCTION: STARFLEETOP 0x005567fc ??1tGetAuctionShipsResponse@tGetAuctionShipsRequest@nStoredProcedureArguments@@UAE@XZ

#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DateAndTime.h"

nDataStore::tOutput& dc_WriteAuctionItems( nDataStore::tOutput& output, const fn_00556ab0_Member& value );
nDataStore::tInput& dc_ReadAuctionItems( nDataStore::tInput& input, fn_00556ab0_Member& value );

// FUNCTION: STARFLEETOP 0x00556831
void nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsResponse::StreamOut( nDataStore::tOutput& output ) const
{
	// MATCH-ONLY: the linker shares tDateAndTime::StreamOut with nSwitch::tResponse::StreamOut.
	static_cast<const tDateAndTime*>( static_cast<const nDataStore::tStreamable*>( this ) )->tDateAndTime::StreamOut( output );
	dc_WriteAuctionItems( output, field_10 );
}

// FUNCTION: STARFLEETOP 0x00556850
void nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	dc_ReadAuctionItems( input, field_10 );
}
