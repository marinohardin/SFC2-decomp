#include "unsorted/nStoredProcedureArguments__tStoreBattleResultRequest.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"

// FUNCTION: STARFLEETOP 0x0054ceec
void nStoredProcedureArguments::tStoreBattleResultRequest::StreamIn( nDataStore::tInput& input )
{
	input >> field_10;
}

// FUNCTION: STARFLEETOP 0x0054cf07
void nStoredProcedureArguments::tStoreBattleResultRequest::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_10;
}

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0055ff61 _$E29
fn_004bd431_Object g_0055ff61_object;

// FUNCTION: STARFLEETOP 0x0055ff6d
nStoredProcedureArguments::tStoreBattleResultRequest::tStoreBattleResultRequest()
{
}

// FUNCTION: STARFLEETOP 0x0055ffc2
nStoredProcedureArguments::tStoreBattleResultRequest::tStoreBattleResultRequest( const tBattles& battle )
	: field_10( battle )
{
}

// FUNCTION: STARFLEETOP 0x0055ffa6
// FUNCTION: STARFLEETOP 0x00560000
nStoredProcedureArguments::tStoreBattleResultRequest::~tStoreBattleResultRequest()
{
}
