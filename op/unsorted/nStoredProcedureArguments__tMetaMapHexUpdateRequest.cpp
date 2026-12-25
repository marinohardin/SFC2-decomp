// Unit:      unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.cpp
// Functions: 0x0054d08f to 0x0054d225, 7 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nStoredProcedureArguments__tMetaMapHexUpdateRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/fn_0054d279_owner.h"

using namespace nStoredProcedureArguments;

// The vector's stream input and output; the symbol table has no names for them.
nDataStore::tInput& fn_0054d4c0( nDataStore::tInput& input, std::vector<nDatabase::tDatabaseObjectUpdate>& updates );
nDataStore::tOutput& fn_0054d554( nDataStore::tOutput& output, const std::vector<nDatabase::tDatabaseObjectUpdate>& updates );

// FUNCTION: STARFLEETOP 0x0054d08f
tMetaMapHexUpdateRequest::tMetaMapHexUpdateRequest()
{
}

// FUNCTION: STARFLEETOP 0x0054d0b5 ??_GtMetaMapHexUpdateRequest@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor; the constructor below makes this unit emit it with the vtable.
// FUNCTION: STARFLEETOP 0x0054d0d1 ??1tMetaMapHexUpdateRequest@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x0054d106
tMetaMapHexUpdateRequest::tMetaMapHexUpdateRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2 )
	: tRequestWithResponse( replyAddress, param_2 )
{
}

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054d16c
tMetaMapHexUpdateRequest::tMetaMapHexUpdateRequest( tSmartPtr<nSwitch::tAddress> replyAddress, int32 param_2, const nDatabase::tDatabaseObject& object )
	: tRequestWithResponse( replyAddress, param_2 )
{
	nDatabase::tDatabaseObjectUpdate update( object );
	// MATCH-ONLY: push_back, called as the claim of its body (0x0054d279) declares it.
	((fn_0054d279_owner*)&m_18)->fn_0054d279( (int)&update );
}

};

// FUNCTION: STARFLEETOP 0x0054d206
void tMetaMapHexUpdateRequest::StreamIn( nDataStore::tInput& input )
{
	tRequestWithResponse::vfunction3( input );
	fn_0054d4c0( input, m_18 );
}

// FUNCTION: STARFLEETOP 0x0054d225
void tMetaMapHexUpdateRequest::StreamOut( nDataStore::tOutput& output ) const
{
	tRequestWithResponse::StreamOut( output );
	fn_0054d554( output, m_18 );
}
