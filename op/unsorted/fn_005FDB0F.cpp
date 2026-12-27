// Unit:      unsorted/fn_005FDB0F.cpp
// Functions: 0x005fdb0f to 0x005fdd82, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <vector>

#include "unsorted/tShip.h"
#include "unsorted/fn_004859f4_tree.h"
#include "unsorted/fn_00485d7f_tree.h"
#define SUPPLY_DOCK_INFO_ASSIGN
#include "unsorted/tSupplyDockInfo.h"

#include "unsorted/nAsyncClientPlayerProcedures__tGetSupplyDockInfo.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/SingleAccessWrapper.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_0042a480_object.h"
#include "unsorted/fn_004d16cf_owner.h"
#include "unsorted/fn_00558ddd_Object.h"
#include "unsorted/fn_005d2a41_Object.h"
#include "unsorted/nStoredProcedureArguments__tGetClientCharacterRequest.h"
#include "unsorted/nStoredProcedureArguments__tGetSupplyDockInfoRequest.h"
#include "unsorted/tAccessPointer_0060422e.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tObject_005d27f1.h"
#include "unsorted/tObject_0092deb4.h"

template<> std::vector<tShip>& std::vector<tShip>::operator=( const std::vector<tShip>& _X );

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

// MATCH-ONLY: the casts name the folded Done (0x005f4352) by its one symbol, as
// unsorted/fn_00531000.cpp does.
template<> inline tAccessPointer< fn_0042a480_object, tSingleAccessWrapper< fn_0042a480_object > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}
template<> inline tAccessPointer< std::vector< int >, tSingleAccessWrapper< std::vector< int > > >::~tAccessPointer()
{
	reinterpret_cast<tAccessPointer_0060422e*>( this )->Done();
}

// Asks the server for the supply dock of the player's character.
// MATCH-ONLY: the casts reach the folded functions under the names the symbol table has: the
// pointer's operator* (0x00604259) and 0x00719490; tObject_005d27f1 is laid out as
// fn_005d2a41_Object.
// FUNCTION: STARFLEETOP 0x005fdb0f
void nAsyncClientPlayerProcedures::tGetSupplyDockInfo::fn_005fdb0f( const nDataStore::tBuffer* pBuffer )
{
	nLog::info << "MetaClient: kGetSupplyDockInfo" << nLog::report;

	fn_00719050();

	nStoredProcedureArguments::tGetSupplyDockInfoRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ),
		( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
	field_1c->fn_00714020( ( (fn_005d2a41_Object*)fn_005d27f1() )->fn_005d2bdc().Get(), 5, &request );
}

// Reads the supply dock the server answers with, stores its ships in the player's character and the
// whole in the player, and hands the character's ID to a notifier agent.
// MATCH-ONLY: the casts reach the folded functions under the names the symbol table has: the
// response's ships (0x00558ddd) and value (0x0058c2e1) and the pointer's operator* (0x00604259).
// FUNCTION: STARFLEETOP 0x005fdc04
void nAsyncClientPlayerProcedures::tGetSupplyDockInfo::fn_005fdc04( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	nStoredProcedureArguments::tGetSupplyDockInfoRequest::tGetSupplyDockInfoResponse response;
	input >> response;

	fn_00719050();

	( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a7bf(
		*(const std::vector< fn_0054185f_ship >*)( (fn_00558ddd_Object&)response ).fn_00558ddd() );
	(tSupplyDockInfo&)*(tAccessPointer< int, int >&)( (fn_004d16cf_owner*)gObject_0092deb4 )->fn_004d16cf() =
		*(const tSupplyDockInfo*)( (nStoredProcedureArguments::tGetClientCharacterRequest::tGetClientCharacterResponse&)response ).fn_0058c2e1();

	tNotifierAgent agent;
	agent.fn_005cbf61( ( (fn_0042a480_object&)*(tAccessPointer< int, int >&)gObject_0092deb4->fn_004d16b2() ).FUN_0042a9ba() );
}

// HYPOTHESIS: the compiler's implicit assignment of tSupplyDockInfo; its members' calls fit no
// other class.
// FUNCTION: STARFLEETOP 0x005fdd82 ??4tSupplyDockInfo@@QAEAAV0@ABV0@@Z

// MATCH-ONLY: never called; taking the address makes the compiler emit the assignment above.
typedef tSupplyDockInfo& (tSupplyDockInfo::*fn_005fdd82_assign)( const tSupplyDockInfo& );
fn_005fdd82_assign fn_005fdd82_use()
{
	return &tSupplyDockInfo::operator=;
}
