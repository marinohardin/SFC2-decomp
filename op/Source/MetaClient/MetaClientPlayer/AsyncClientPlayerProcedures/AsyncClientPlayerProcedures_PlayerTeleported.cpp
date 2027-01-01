// Unit:      Source/MetaClient/MetaClientPlayer/AsyncClientPlayerProcedures/AsyncClientPlayerProcedures_PlayerTeleported.cpp
// Functions: 0x005fe1a3 to 0x005fe2f8, 2 in op/UNITS.tsv
// Evidence:  assert-path (the original's assertion strings name this file)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Database/DatabaseID.h"
#include "Common/Exceptions/Validate.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_005531b1_owner.h"
#include "unsorted/nAsyncClientPlayerProcedures__tPlayerTeleported.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterPositionRequest__tGetCharacterPositionResponse.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tMetaMapHex.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"

// MATCH-ONLY: the SDK's inline tOptex destructor with its body in view (the game's copy is
// 0x004296c8); with throw() no unwind state is set before the call. The SDK declares no throw().
inline tOptex::~tOptex() throw()
{
	if( fUse != tThreadState::kIgnoreThreadObject )
	{
		if( fUseCriticalSections && fpSharedInfo != NULL )
		{
			::DeleteCriticalSection( &fpSharedInfo->fCriticalSection );
		}
		if( fEvent != NULL )
		{
			::CloseHandle( fEvent );
		}
		if( fFileMapping == NULL )
		{
			delete fpSharedInfo;
		}
		else
		{
			::UnmapViewOfFile( fpSharedInfo );
			::CloseHandle( fFileMapping );
		}
	}
}

// MATCH-ONLY: the exe folds the getter with tBaseException::GetFile (0x006fd600); defined inline
// over that name, as nSwitch__tResponse.h asks.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// Instance is claimed as the free function 0x005d27f1.
// MATCH-ONLY: this inline body reaches it by that name; the validate text needs Instance.
inline tAddressMgr* tAddressMgr::Instance() { return (tAddressMgr*)fn_005d27f1(); }

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// PlayerRelayC.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// The callback for message 3: asks the character relay for the position of the player's character;
// the answer comes back as message 4.
// MATCH-ONLY: the casts reach folded functions under the names they are claimed with: the
// procedure's address (0x00719490) and the access pointer's operator* (0x00604259).
// The original's assertion records the validate on line 65.
// FUNCTION: STARFLEETOP 0x005fe1a3
void nAsyncClientPlayerProcedures::tPlayerTeleported::fn_005fe1a3( const nDataStore::tBuffer* pBuffer )
{
	nLog::info << "MetaClient: kPlayerTeleported" << nLog::report;

	fn_00719050();

	nStoredProcedureArguments::tGetCharacterPositionRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 4 ),
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );

#line 65
	validate( tAddressMgr::Instance()->GetCharacterRelayAddress() );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress(), 0x10, &request );
}
#line 94 "AsyncClientPlayerProcedures_PlayerTeleported.cpp"

// The callback for message 4, the character relay's answer: moves the player's character to the
// hex it sent and tells the notifier.
// MATCH-ONLY: the casts reach folded functions under the names they are claimed with: the
// response's hex (+0x10, 0x0058c2e1), its point (+0xe0, 0x005531b1) and the access pointer's
// operator* (0x00604259). The validates are written out: their texts have the original's names of
// 0x00539f04 and 0x00539f50. The original's assertions record them on lines 90 and 91.
// FUNCTION: STARFLEETOP 0x005fe2f8
void nAsyncClientPlayerProcedures::tPlayerTeleported::fn_005fe2f8( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharacterPositionRequest::tGetCharacterPositionResponse response;
	input >> response;

	fn_00719050();

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
	{
		tMetaMapHex newHex( *(const tMetaMapHex*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
		if( !( newHex.fn_00539f04() != -1 ) )
		{
			nException::tValidationFailed failed( "newHex.GetX() != -1", __FILE__, 90 );
			failed.ReportException();
		}
		if( !( newHex.fn_00539f50() != -1 ) )
		{
			nException::tValidationFailed failed( "newHex.GetY() != -1", __FILE__, 91 );
			failed.ReportException();
		}

		fn_0042a480_object& character = (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2();
		character.FUN_0042a8b7( newHex );
		character.FUN_0042a68f( tHexPoint( newHex.fn_00539f04(), newHex.fn_00539f50() ) );
		character.FUN_0042a6ea( *(const tHexPoint*)( (fn_005531b1_owner&)response ).fn_005531b1() );

		tNotifierAgent agent;
		agent.fn_005cbf12( ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
	}
	else
	{
		nLog::error << "Did not get character position" << nLog::report;
		throw;
	}
}
