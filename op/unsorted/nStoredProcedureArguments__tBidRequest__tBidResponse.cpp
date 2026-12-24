// Unit:      unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.cpp
// Functions: 0x00555faa to 0x005561f8, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.h"

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x0055601c ??1tBidResponse@tBidRequest@nStoredProcedureArguments@@UAE@XZ

// The assignment is tAuctionItem's implicit one (0x005560f7), emitted here.
// FUNCTION: STARFLEETOP 0x00556063
nStoredProcedureArguments::tBidRequest::tBidResponse::tBidResponse( int32 param_1, const tAuctionItem* item, nDatabase::tID id, int32 param_4, int32 param_5 )
	: tResponse( param_1 ), field_b8( id ), field_c8( param_4 ), field_cc( param_5 )
{
	if( item )
		field_10 = *item;
}

// FUNCTION: STARFLEETOP 0x005560f7 ??4tAuctionItem@@QAEAAV0@ABV0@@Z
