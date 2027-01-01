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
#include "unsorted/fn_0054b6b4_owner.h"
#include "unsorted/fn_0054d279_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetNearestBaseRequest.h"
#include "unsorted/nStoredProcedureArguments__tUpdateCharactersRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tGetNearestBaseResponse.h"
#include "unsorted/tObject_005d27f1.h"

// MATCH-ONLY: declared only, so that they are called out of line (0x0053d691 and 0x0053f4ea).
template<> std::vector<nDatabase::tID>::~vector();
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
#line 63 "AsyncCharacterProcedures_MoveToNearestBase.cpp"

// The callback for the map's answer: keeps the base's place and asks the character server for the
// character, to be updated; without a base nearby the character stays and the procedure ends.
// HYPOTHESIS: slot 2 (vfunction3) ends the procedure; the request's getter gives its identifiers to
// be changed, but is declared const.
// MATCH-ONLY: the casts reach the folded getters (0x0054b6b4, 0x00719490) and 0x005d2f20 under the
// names the symbol table has.
// FUNCTION: STARFLEETOP 0x00597dcd
void nAsyncCharacterProcedures::tMoveToNearestBase::fn_00597dcd( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetNearestBaseRequest::tGetNearestBaseResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;

	if( response.GetResult() != nSwitch::tResponse::kSuccess )
	{
		nLog::info << "MTB: No base nearby, leaving at same location." << nLog::report;
		vfunction3();
		return;
	}

	m_60 = ( (fn_0054b6b4_owner&)response ).fn_0054b6b4();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 17 ), false );
	( (std::vector<nDatabase::tID>&)request.fn_0055e877() ).push_back( m_44.m_0c );
	fn_00719050();
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress().Get(), 9, &request );
}

// The callback for the character, read to be updated: moves it to the base's place and writes it back.
// HYPOTHESIS: what the flag 0x00543bdd clears means is not known.
// MATCH-ONLY: the casts reach the folded getters (0x0055e877, 0x0058c2e1, 0x00719490), 0x005d2f20 and
// the vector's push_back (0x0054d279) under the names the symbol table has; fn_005430ad_owner is the
// character's record under another name.
// The original's assertion records the validate on line 158.
// FUNCTION: STARFLEETOP 0x00597f41
void nAsyncCharacterProcedures::tMoveToNearestBase::fn_00597f41( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	nLog::info << "MTB: OnGetCharacterForUpdate()" << nLog::report;

	if( response.GetResult() != nSwitch::tResponse::kSuccess )
	{
		nLog::error << "Tried to move a character, but the character object is not included in the message" << nLog::report;
		throw;
	}

	std::vector< tServCharacter >& characters = *(std::vector< tServCharacter >*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1();
	fn_005430ad_owner* aCharacter = (fn_005430ad_owner*)characters.begin();
#line 158
	validate( aCharacter );

	aCharacter->fn_00543a20( m_60 );
	aCharacter->fn_00543bdd( false );

	nStoredProcedureArguments::tUpdateCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 18 ) );
	fn_00719050();
	{
		nDatabase::tDatabaseObjectUpdate update( *characters.begin() );
		( (fn_0054d279_owner&)( (const nStoredProcedureArguments::tGetCharactersRequest&)request ).fn_0055e877() ).fn_0054d279( (int)&update );
	}
	field_1c->fn_00714020( ( (tAddressMgr*)fn_005d27f1() )->GetCharacterRelayAddress().Get(), 10, &request );
}
#line 129 "AsyncCharacterProcedures_MoveToNearestBase.cpp"
