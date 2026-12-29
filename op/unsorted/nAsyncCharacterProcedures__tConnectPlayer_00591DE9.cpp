// Unit:      unsorted/nAsyncCharacterProcedures__tConnectPlayer_00591DE9.cpp
// Functions: 0x00591de9 to 0x00591efe, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tConnectPlayer.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_00555ba7_owner.h"
#include "unsorted/nStoredProcedureArguments__tClearMissionEvent.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_005d27f1.h"

// MATCH-ONLY: the exe folds the getter with tBaseException::GetFile (0x006fd600); defined inline
// over that name, as nSwitch__tResponse.h asks.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for the client's request: asks the database for the character it names.
// MATCH-ONLY: the linker folded the getters this calls with others of the same code; the casts
// reach them under the names the symbol table has. tAsyncProcedure::fn_00719490 (0x00719490) is
// tThreadPool::GetThreadCount there, the request's character (its +0x18, 0x0055e877) is read by
// tGetCharactersRequest's getter and its string at +0x110 by fn_00555ba7_owner's.
// HYPOTHESIS: the character is a tClientCharacter, whose getters are claimed on fn_0042a480_object.
// FUNCTION: STARFLEETOP 0x00591de9
void nAsyncCharacterProcedures::tConnectPlayer::fn_00591de9( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_4c;
	fn_00719050();

	nStoredProcedureArguments::tCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 3 ),
		( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_4c ).fn_0055e877() ).FUN_0042a99a(),
		( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_4c ).fn_0055e877() ).FUN_0042aa0b(),
		*(const std::string*)( (fn_00555ba7_owner&)field_4c ).fn_00555ba7(),
		( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_4c ).fn_0055e877() ).FUN_0042a92f() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0xd, &request );
}

// The callback for the database's answer: a character that was found has its mission cleared, and
// the answer goes back to the client. The request is called through a reference: the original goes
// through its vftable.
// FUNCTION: STARFLEETOP 0x00591efe
void nAsyncCharacterProcedures::tConnectPlayer::fn_00591efe( const nDataStore::tBuffer* buffer )
{
	try
	{
		nDataStore::tInput input( buffer );
		nStoredProcedureArguments::tCharacterRequest::tCharacterResponse response( 0 );
		input >> response;
		fn_00719050();

		int32 result = response.GetResult();
		if( result == nSwitch::tResponse::kSuccess )
		{
			response.fn_00716310( 2 );
			nStoredProcedureArguments::tClearMissionEvent event( ( (fn_0042a480_object*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->FUN_0042a9ba() );
			field_1c->fn_00714020( fn_005d27f1()->fn_005d2ff1().Get(), 5, &event );
		}
		nSwitch::tRequestWithResponse& request = field_4c;
		field_1c->fn_00714020( request.vfunction8().Get(), 2, &response );
	}
	catch( ... )
	{
		nLog::error << "CS:ConnectPlayer: Failed with sending kCharacterLoggedOn" << nLog::report;
		throw;
	}
}
