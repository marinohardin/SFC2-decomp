// Unit:      unsorted/nAsyncClientSupplyDockProcedures__tCharacterShipsChanged_005F4827.cpp
// Functions: 0x005f4827 to 0x005f4855, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"
#include "Common/Log/LogStream.h"
#include "unsorted/nAsyncClientSupplyDockProcedures__tCharacterShipsChanged.h"

namespace nDataStore
{
	class tBuffer;
}

namespace nAsyncClientSecurityProcedures { class tInitialize; }

// The relay the procedure was built with; empty lines keep the line numbers.
#include "unsorted/fn_005f6799_owner.h"





// FUNCTION: STARFLEETOP 0x005f4827
void nAsyncClientSupplyDockProcedures::tCharacterShipsChanged::fn_005f4827( const nDataStore::tBuffer* buffer )
{
	nLog::info << "MetaClient: kCharacterShipsChanged" << nLog::report;
	fn_00719050();
	( (fn_005f6799_owner*)field_44 )->fn_005f6799();
}

// MATCH-ONLY: serves 0x005f4855, the deleting destructor; the explicit specialization gives
// the claim a destructor definition, inline so that the deleting destructor expands it.
// FUNCTION: STARFLEETOP 0x005f4855
template<>
inline tMemberCallback<nAsyncClientSecurityProcedures::tInitialize, const nDataStore::tBuffer*>::~tMemberCallback()
{}

// MATCH-ONLY: the explicit instantiation makes this unit emit it.
template class tMemberCallback<nAsyncClientSecurityProcedures::tInitialize, const nDataStore::tBuffer*>;
