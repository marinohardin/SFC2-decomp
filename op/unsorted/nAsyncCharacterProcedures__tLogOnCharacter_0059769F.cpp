// Unit:      unsorted/nAsyncCharacterProcedures__tLogOnCharacter_0059769F.cpp
// Functions: 0x0059769f to 0x005978d9, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_00555ba7_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCharacterCtlrS.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has

// MATCH-ONLY: the exe folds the getter with tBaseException::GetFile (0x006fd600); defined inline
// over that name, as nSwitch__tResponse.h asks.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// The callback for the client's request: keeps it and asks the database for the character it names.
// MATCH-ONLY: the linker folded the getters this calls with others of the same code; the casts
// reach them under the names the symbol table has. tAsyncProcedure::fn_00719490 (0x00719490) is
// tThreadPool::GetThreadCount there, the request's character (its +0x18, 0x0055e877) is read by
// tGetCharactersRequest's getter and its string at +0x110 by fn_00555ba7_owner's.
// HYPOTHESIS: the character is a tClientCharacter, whose getters are claimed on fn_0042a480_object.
// FUNCTION: STARFLEETOP 0x0059769f
void nAsyncCharacterProcedures::tLogOnCharacter::fn_0059769f( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_44;
	fn_00719050();

	nStoredProcedureArguments::tCharacterRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 6 ),
		( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877() ).FUN_0042a99a(),
		( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877() ).FUN_0042aa0b(),
		*(const std::string*)( (fn_00555ba7_owner&)field_44 ).fn_00555ba7(),
		( (fn_0042a480_object&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877() ).FUN_0042a92f() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0xf, &request );
}

// The callback for the database's answer: keeps it and asks for the characters with that
// character's identifier; a log on that failed goes to the controller with the result.
// FUNCTION: STARFLEETOP 0x005977b4
void nAsyncCharacterProcedures::tLogOnCharacter::fn_005977b4( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_164;
	fn_00719050();

	if( field_164.GetResult() == nSwitch::tResponse::kSuccess )
	{
		nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 7 ),
			( (fn_0042a480_object*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)field_164 ).fn_0058c2e1() )->FUN_0042a9ba(), false );
		field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x12, &request );
	}
	else
	{
		vfunction3();
		( (tCharacterCtlrS*)field_270 )->fn_005992f5( (const tClientCharacter&)( (nStoredProcedureArguments::tGetCharactersRequest&)field_44 ).fn_0055e877(), field_164.GetResult() );
	}
}

// The callback for the characters: gives the ones found, if any, to the controller with the result.
// FUNCTION: STARFLEETOP 0x005978d9
void nAsyncCharacterProcedures::tLogOnCharacter::fn_005978d9( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	nDataStore::tInput input( pBuffer );
	input >> response;
	fn_00719050();

	if( ( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() ).size() != 0 )
		( (tCharacterCtlrS*)field_270 )->fn_00599271( (std::vector<tServCharacter>&)( (tMetaClientMapQueue&)response ).fn_0058c2e1(), response.GetResult() );
}
