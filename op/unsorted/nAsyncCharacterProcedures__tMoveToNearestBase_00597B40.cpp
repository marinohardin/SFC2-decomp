// Unit:      unsorted/nAsyncCharacterProcedures__tMoveToNearestBase_00597B40.cpp
// Functions: 0x00597b40 to 0x00597b40, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tMoveToNearestBase.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/tAddressMgr.h"

// The callback for the client's request: keeps it and asks the character server for the character
// it names.
// MATCH-ONLY: tAsyncProcedure::fn_00719490 (0x00719490) is folded with tThreadPool::GetThreadCount;
// the cast reaches it under the name the symbol table has.
// HYPOTHESIS: the request's getter gives its identifiers to be changed; it is declared const.
// FUNCTION: STARFLEETOP 0x00597b40
void nAsyncCharacterProcedures::tMoveToNearestBase::fn_00597b40( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> m_44;
	nLog::info << "MTB: OnMoveToNearestBase()" << nLog::report;

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 15 ), false );
	( (std::vector<nDatabase::tID>&)request.fn_0055e877() ).push_back( m_44.m_0c );
	fn_00719050();
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 7, &request );
}
