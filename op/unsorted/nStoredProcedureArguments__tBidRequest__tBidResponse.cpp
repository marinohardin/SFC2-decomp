// Unit:      unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.cpp
// Functions: 0x00555faa to 0x005561f8, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)
#define DATASTORE_OUT_OF_LINE_READ_INT32U	// MATCH-ONLY: StreamIn calls the copy at 0x00535998
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DateAndTime.h"
#include "unsorted/nStoredProcedureArguments__tBidRequest__tBidResponse.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// nothing names the object or its class.
// FUNCTION: STARFLEETOP 0x00555f9e
void fn_00555f9e()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x00555faa
nStoredProcedureArguments::tBidRequest::tBidResponse::tBidResponse() :
	tResponse( 0 ), field_c8( 0 ), field_cc( 0 )
{
}

// MATCH-ONLY: the compiler's scalar deleting destructor, written out as a member.
// FUNCTION: STARFLEETOP 0x00556000
nStoredProcedureArguments::tBidRequest::tBidResponse* nStoredProcedureArguments::tBidRequest::tBidResponse::scalar_deleting_destructor( unsigned char flags )
{
	this->tBidResponse::~tBidResponse();
	if( flags & 1 )
		::operator delete( this );
	return this;
}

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

// MATCH-ONLY: the linker folded nSwitch::tResponse's StreamOut into tDateAndTime's, and the
// long operator<< into the float one (0x00535919).
// FUNCTION: STARFLEETOP 0x005561a7
void nStoredProcedureArguments::tBidRequest::tBidResponse::StreamOut( nDataStore::tOutput& output ) const
{
	reinterpret_cast< const tDateAndTime* >( this )->tDateAndTime::StreamOut( output );
	output << field_10 << field_b8 << field_c8 << field_cc;
}

// MATCH-ONLY: the two longs are read by the unsigned operator>> (0x00535998), where the linker
// folded the 4-byte readers.
// FUNCTION: STARFLEETOP 0x005561f8
void nStoredProcedureArguments::tBidRequest::tBidResponse::StreamIn( nDataStore::tInput& input )
{
	tResponse::StreamIn( input );
	input >> field_10 >> field_b8 >> reinterpret_cast< int32u& >( field_c8 ) >> reinterpret_cast< int32u& >( field_cc );
}
