// Unit:      Meta/Servers/Character/AsyncCharacterProcedures/AsyncCharacterProcedures_MoveToNearestBase.cpp
// Functions: 0x00597c37 to 0x00597f41, 3 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/nAsyncCharacterProcedures__tMoveToNearestBase.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005430ad_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

// MATCH-ONLY: declared only, so that it is called out of line (0x0053f4ea).
template<> std::vector<tServCharacter>::~vector();

// MATCH-ONLY: the exe folds the getter with tBaseException::GetFile (0x006fd600); defined inline
// over that name, as nSwitch__tResponse.h asks.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for the character asked for: asks the map for the base nearest to it.
// MATCH-ONLY: the casts reach the folded getters (0x0058c2e1, 0x00719490) under the names the symbol
// table has; fn_005430ad_owner is the character's record under another name.
// The original's assertion records the validate on line 96.
// FUNCTION: STARFLEETOP 0x00597c37
void nAsyncCharacterProcedures::tMoveToNearestBase::fn_00597c37( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	nLog::info << "MTB: OnReceiveCharacter()" << nLog::report;

	if( response.GetResult() != nSwitch::tResponse::kSuccess )
	{
		nLog::error << "Tried to get info on character, but the character object is not included in the message" << nLog::report;
		throw;
	}

	fn_005430ad_owner* aCharacter =(fn_005430ad_owner*)( *(std::vector< tServCharacter >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() ).begin();
#line 96
	validate( aCharacter );

	nStoredProcedureArguments::tGetNearestBaseRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 16 ), aCharacter->fn_005434a3(), aCharacter->fn_005434b1() );
	fn_00719050();
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetMapRelayAddress().Get(), 0x19, &request );
}
#line 58 "AsyncCharacterProcedures_MoveToNearestBase.cpp"
