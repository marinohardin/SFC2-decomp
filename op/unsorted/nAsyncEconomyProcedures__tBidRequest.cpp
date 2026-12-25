#include "Switch/AsyncProcedure.h"
#include "Common/Database/DatabaseID.h"
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/fn_00571b81_vector.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"

// HYPOTHESIS: the stream operator for the vector at +0x48 (0x0055658f, cdecl); its element type
// is not recovered.
nDataStore::tOutput& fn_0055658f( nDataStore::tOutput& output, const fn_005717f7_vector& value );

// HYPOTHESIS: the matching reader for the vector at +0x48 (0x005565e9, cdecl).
nDataStore::tInput& fn_005565e9( nDataStore::tInput& input, fn_005717f7_vector& value );

#include "unsorted/nStoredProcedureArguments__tBidRequest.h"
// nStoredProcedureArguments::tBidRequest is declared there; empty lines keep the line numbers.





















#include "unsorted/nAsyncEconomyProcedures__tBidRequest.h"
// nAsyncEconomyProcedures::tBidRequest is declared there; empty lines keep the line numbers.














using namespace nAsyncEconomyProcedures;

// The implicit destructor, emitted here for field_50.
// FUNCTION: STARFLEETOP 0x005562cc ??1tBidRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0055631c
nStoredProcedureArguments::tBidRequest::tBidRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, nDatabase::tID param_4, int32 param_5, int32 param_6 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_28( param_4 ), field_38( param_5 ), field_3c( param_6 ), field_40( 1.0 )
{
}

// MATCH-ONLY: calls the vector's copy constructor by the name its body is claimed under.
inline fn_005717f7_vector::fn_005717f7_vector( const fn_00571b81_vector& x )
{
	( (fn_00571b81_vector*)this )->fn_00571b81_vector::fn_00571b81_vector( x );
}

// FUNCTION: STARFLEETOP 0x005563dd
nStoredProcedureArguments::tBidRequest::tBidRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, nDatabase::tID param_3, nDatabase::tID param_4, int32 param_5, int32 param_6, double param_7, const fn_005717f7_vector& param_8 )
	: tRequestWithResponse( replyAddress, param_2 ), field_18( param_3 ), field_28( param_4 ), field_38( param_5 ), field_3c( param_6 ), field_40( param_7 ), field_48( (const fn_00571b81_vector&)param_8 )
{
}

// FUNCTION: STARFLEETOP 0x005564a0
void nStoredProcedureArguments::tBidRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	fn_0055658f( output << field_18 << field_28 << field_38 << field_3c << field_40, field_48 );
}

// FUNCTION: STARFLEETOP 0x005564fa
void nStoredProcedureArguments::tBidRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	fn_005565e9( input >> field_18 >> field_28 >> field_38 >> field_3c >> field_40, field_48 );
}

// FUNCTION: STARFLEETOP 0x005a656a
// FUNCTION: STARFLEETOP 0x005a6586
nAsyncEconomyProcedures::tBidRequest::~tBidRequest()
{
}
