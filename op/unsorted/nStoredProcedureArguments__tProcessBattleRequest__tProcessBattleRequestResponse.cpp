// Unit:      unsorted/nStoredProcedureArguments__tProcessBattleRequest__tProcessBattleRequestResponse.cpp
// Functions: 0x005aeb78 to 0x005aeb78, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nAsyncMapProcedures__tMoveAIs.h"
#include "unsorted/nStoredProcedureArguments__tProcessBattleRequest.h"

// MATCH-ONLY: the exe folds this getter with nException::tBaseException::GetFile (0x006fd600); the
// cast calls it under that name.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for the answer to a tProcessBattleRequest.
// FUNCTION: STARFLEETOP 0x005aeb78
void nAsyncMapProcedures::tMoveAIs::OnBattleProcessed( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tProcessBattleRequest::tProcessBattleRequestResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	if( response.GetResult() != nSwitch::tResponse::kSuccess )
		nLog::error << "tMoveAIs::OnBattleProcessed did not get back a success when requesting to process battles" << nLog::report;

	fn_005aea1f();
}
