// Unit:      unsorted/fn_00595D6A.cpp
// Functions: 0x00595d6a to 0x00595feb, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/AsyncProcedure.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nSwitch__tAddress.h"
#include "Switch/Switch.h"
#include "unsorted/tAddressMgr.h"
#include "Common/Thread/ThreadPool.h"

#include "unsorted/fn_00595d6a_object.h"
#include "Common/Exceptions/BaseException.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/nAsyncCharacterProcedures__tGetClientCharacter.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
#include "unsorted/tClientCharacter.h"

// MATCH-ONLY: the exe folds the getter with tBaseException::GetFile (0x006fd600); defined inline
// over that name, as nSwitch__tResponse.h asks.
inline int32 nSwitch::tResponse::GetResult() const
{
	return (int32)( (nException::tBaseException*)this )->tBaseException::GetFile();
}

// MATCH-ONLY: the linker folded tAsyncProcedure::fn_00719490 (0x00719490) with
// tThreadPool::GetThreadCount; the cast reaches the body under that name.
// FUNCTION: STARFLEETOP 0x00595d6a
void fn_00595d6a_object::fn_00595d6a( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_50;
	fn_00719050();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 9 ), field_50.fn_0055e877(), field_50.fn_0055e896() );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x14, &request );
}

// The callback for the database's answer: makes client characters from the ones found and
// starts on the first; with none found it goes straight to 0x0059607d.
// MATCH-ONLY: the response's getter is folded with others of the same code; the casts reach it
// under a name the symbol table has. The return in the else branch gives that path its own
// unwind state (2, before the other's 3), as the original has.
// FUNCTION: STARFLEETOP 0x00595e48
void nAsyncCharacterProcedures::tGetClientCharacter::fn_00595e48( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetCharactersRequest::tGetCharactersResponse response( 0 );
	input >> response;
	fn_00719050();

	field_7c = 2;
	if( ( (std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() )->size() > 0 )
	{
		field_7c = 0;
		fn_00596119( *(std::vector<tServCharacter>*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1(), field_80 );
		field_90 = field_80.field_04;
		fn_00595feb();
	}
	else
	{
		fn_0059607d();
		return;
	}
}

// The callback for the map's answer: gives the character its hex, then goes on to the next one
// or, after the last, to 0x0059607d.
// HYPOTHESIS: tClientCharacter's setter is claimed on fn_0042a480_object.
// FUNCTION: STARFLEETOP 0x00595f23
void nAsyncCharacterProcedures::tGetClientCharacter::fn_00595f23( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse response;
	input >> response;

	if( response.GetResult() == nSwitch::tResponse::kSuccess )
		( (fn_0042a480_object*)field_90 )->FUN_0042a8b7( response.m_10 );

	if( ++field_90 != field_80.field_08 )
		fn_00595feb();
	else
		fn_0059607d();
}

// Asks the map for the hex of the character that waits for it; 0x00595f23 takes the answer.
// HYPOTHESIS: tClientCharacter's getter is claimed on fn_0042a480_object.
// FUNCTION: STARFLEETOP 0x00595feb
void nAsyncCharacterProcedures::tGetClientCharacter::fn_00595feb()
{
	nStoredProcedureArguments::tMetaMapHexRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xa ), ( (fn_0042a480_object*)field_90 )->FUN_0042abe4() );
	field_1c->fn_00714020( field_4c.Get(), 0xa, &request );
}
