// Unit:      unsorted/nAsyncClientPlayerProcedures__tCharacterRankChanged_005FD94E.cpp
// Functions: 0x005fd94e to 0x005fd94e, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncClientPlayerProcedures__tCharacterRankChanged.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Exceptions/BaseException.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/nStoredProcedureArguments__tGetCharacterRankRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tObject_0092deb4.h"

using nException::tBaseException;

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

// The folded operator* (0x00604259), claimed in tMetaClientPlayerListPanel__tRemoveItem.cpp.
template<> int& tAccessPointer< int, int >::operator*();

// MATCH-ONLY: the cast names the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

namespace nAsyncClientPlayerProcedures
{

// Reads the rank the character server answers with and stores it in the player's character.
// MATCH-ONLY: the casts reach the folded functions under the names the symbol table has: the
// response's result (0x006fd600) and value (0x0058c2e1) and the pointer's operator* (0x00604259).
// FUNCTION: STARFLEETOP 0x005fd94e
void tCharacterRankChanged::fn_005fd94e( const nDataStore::tBuffer* pBuffer )
{
	nStoredProcedureArguments::tGetCharacterRankRequest::tGetCharacterRankResponse response;
	nDataStore::tInput input( pBuffer );
	input >> response;

	fn_00719050();

	if( !( (tBaseException&)response ).tBaseException::GetFile() )
	{
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a623(
			*(int32*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1() );
	}
	else
	{
		nLog::error << "Did not get character rank" << nLog::report;
		throw;
	}
}

}
