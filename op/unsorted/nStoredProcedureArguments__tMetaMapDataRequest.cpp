//	nStoredProcedureArguments__tMetaMapDataRequest.cpp
//
//	The map data request. Original file unknown.
//
#define DATASTORE_OUT_OF_LINE_GET	// MATCH-ONLY: the original calls the out-of-line copy of tInput::Get (0x0042a309)
#include "Meta/MetaDatabase/StoredProcedures/MapProcedures/MetaMapDataRequest.h"
#include "Common/DataStore/DataStoreInput.h"

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054c544
tMetaMapDataRequest::tMetaMapDataRequest()
{
}

// The body is empty in the original too: 0x0054c5d2 only restores the vftable and goes on to
// the base destructor.
// FUNCTION: STARFLEETOP 0x0054c556
// FUNCTION: STARFLEETOP 0x0054c5d2
tMetaMapDataRequest::~tMetaMapDataRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054c61e
void tMetaMapDataRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );

	input >> field_18;
	input >> field_19;
}

}
