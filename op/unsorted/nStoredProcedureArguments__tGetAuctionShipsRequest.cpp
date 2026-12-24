// Unit:      unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest.cpp
// Functions: 0x0055686f to 0x00556a76, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/fn_00571b81_vector.h"
#include "unsorted/nStoredProcedureArguments__tGetAuctionShipsRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// HYPOTHESIS: the reader for the vector at +0x2c (0x005565e9, cdecl).
nDataStore::tInput& fn_005565e9( nDataStore::tInput& input, fn_005717f7_vector& value );

// HYPOTHESIS: the writer for the vector at +0x2c (0x0055658f, cdecl).
nDataStore::tOutput& fn_0055658f( nDataStore::tOutput& output, const fn_005717f7_vector& value );

// MATCH-ONLY: calls the vector's copy constructor by the name its body is claimed under.
inline fn_005717f7_vector::fn_005717f7_vector( const fn_00571b81_vector& x )
{
	( (fn_00571b81_vector*)this )->fn_00571b81_vector::fn_00571b81_vector( x );
}

// FUNCTION: STARFLEETOP 0x0055686f
nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsRequest()
	: field_18( 0 ), field_28( 1.0f )
{
}

// MATCH-ONLY: the compiler's deleting destructor, written out as a member: the harness takes no
// claim by symbol on it here. With inline expansion off it calls the implicit destructor.
#pragma inline_depth(0)
// FUNCTION: STARFLEETOP 0x005568bf
nStoredProcedureArguments::tGetAuctionShipsRequest* nStoredProcedureArguments::tGetAuctionShipsRequest::scalar_deleting_destructor( unsigned char flags )
{
	this->tGetAuctionShipsRequest::~tGetAuctionShipsRequest();
	if( flags & 1 )
		::operator delete( this );
	return this;
}
#pragma inline_depth()

// The implicit destructor.
// FUNCTION: STARFLEETOP 0x005568db ??1tGetAuctionShipsRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055691f
nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_28( 1.0f )
{
}

// FUNCTION: STARFLEETOP 0x005569ad
nStoredProcedureArguments::tGetAuctionShipsRequest::tGetAuctionShipsRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tID& param_3, float param_4, const fn_005717f7_vector& param_5 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_28( param_4 ), field_2c( (const fn_00571b81_vector&)param_5 )
{
}

// FUNCTION: STARFLEETOP 0x00556a3d
void nStoredProcedureArguments::tGetAuctionShipsRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	fn_0055658f( output << field_18 << field_28, field_2c );
}

// FUNCTION: STARFLEETOP 0x00556a76
void nStoredProcedureArguments::tGetAuctionShipsRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	fn_005565e9( input >> field_18 >> field_28, field_2c );
}
