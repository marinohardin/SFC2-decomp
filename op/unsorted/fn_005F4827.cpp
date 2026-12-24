// Unit:      unsorted/fn_005F4827.cpp
// Functions: 0x005f4827 to 0x005f4855, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/MemberCallback.h"

namespace nDataStore
{
	class tBuffer;
}

namespace nAsyncClientSecurityProcedures { class tInitialize; }

// MATCH-ONLY: serves 0x005f4855, the deleting destructor; the explicit specialization gives
// the claim a destructor definition, inline so that the deleting destructor expands it.
// FUNCTION: STARFLEETOP 0x005f4855
template<>
inline tMemberCallback<nAsyncClientSecurityProcedures::tInitialize, const nDataStore::tBuffer*>::~tMemberCallback()
{}

// MATCH-ONLY: the explicit instantiation makes this unit emit it.
template class tMemberCallback<nAsyncClientSecurityProcedures::tInitialize, const nDataStore::tBuffer*>;
