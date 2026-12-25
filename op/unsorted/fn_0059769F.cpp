// Unit:      unsorted/fn_0059769F.cpp
// Functions: 0x0059769f to 0x005978d9, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tLogOnCharacter.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_00555ba7_owner.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tAddressMgr.h"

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
