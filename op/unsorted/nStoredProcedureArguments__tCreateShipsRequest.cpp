#define DATASTORE_OUT_OF_LINE_READ_INT32U
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/tMetaSpecLoader.h"
#include "unsorted/nStoredProcedureArguments__tCreateShipsRequest.h"

// unsorted/fn_00557C15.cpp
namespace nDataStore
{
template<> tInput& operator>>( tInput& input, std::vector< tMetaSpecLoader::tCreateShipParams >& value );
};

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x00557bac
void tCreateShipsRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	fn_00557c15( output << field_18, field_2c ) << field_1c;
}

// FUNCTION: STARFLEETOP 0x00557be0
void tCreateShipsRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );

	// MATCH-ONLY: the request's vector, read as the standard vector it probably is.
	nDataStore::operator>>( input >> field_18, *(std::vector< tMetaSpecLoader::tCreateShipParams >*)&field_2c ) >> field_1c;
}

};
