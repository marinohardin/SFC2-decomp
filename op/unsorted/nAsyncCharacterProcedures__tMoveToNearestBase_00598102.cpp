// Unit:      unsorted/nAsyncCharacterProcedures__tMoveToNearestBase_00598102.cpp
// Functions: 0x00598102 to 0x00598102, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tMoveToNearestBase.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest__tUpdateCharactersResponse.h"
#include "unsorted/tNotifierAgent.h"

// MATCH-ONLY: the exe folds the getter with tBaseException::GetFile (0x006fd600); defined inline
// over that name, as nSwitch__tResponse.h asks.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for the database's answer: tells the listeners that the character moved.
// FUNCTION: STARFLEETOP 0x00598102
void nAsyncCharacterProcedures::tMoveToNearestBase::fn_00598102( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tUpdateCharactersRequest::tUpdateCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	nLog::info << "MTB: OnCharacterUpdated()" << nLog::report;

	if( response.GetResult() != nSwitch::tResponse::kSuccess )
	{
		nLog::error << "Tried to update a character (move), but the character object is not included in the message" << nLog::report;
		throw;
	}

	tNotifierAgent agent;
	agent.fn_005cbd35( m_44.m_0c );
	agent.fn_005cbfb0();
	fn_00719050();
}
