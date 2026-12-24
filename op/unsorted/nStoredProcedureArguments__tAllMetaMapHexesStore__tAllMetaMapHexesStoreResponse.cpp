// Unit:      unsorted/nStoredProcedureArguments__tAllMetaMapHexesStore__tAllMetaMapHexesStoreResponse.cpp
// Functions: 0x005ad450 to 0x005ad450, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "unsorted/fn_005b789c_owner.h"
#include "unsorted/fn_005b78b9_owner.h"
#include "unsorted/nAsyncMapProcedures__tInitialize.h"
#include "unsorted/nStoredProcedureArguments__tAllMetaMapHexesStore.h"

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for message 5; the symbol table names it after the response it reads.
// HYPOTHESIS: the class of the member at +0x44 is not recovered; it is cast to the owners of the
// two getters.
// FUNCTION: STARFLEETOP 0x005ad450
void nAsyncMapProcedures::tInitialize::fn_005ad450( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tAllMetaMapHexesStore::tAllMetaMapHexesStoreResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		fn_005ad503( ( (fn_005b789c_owner*)field_44 )->fn_005b789c(), ( (fn_005b78b9_owner*)field_44 )->fn_005b78b9() );
	}
	else
	{
		nLog::error << "Failed to store hexes, aborting Map tInitialize" << nLog::report;
		vfunction3();
	}
}
