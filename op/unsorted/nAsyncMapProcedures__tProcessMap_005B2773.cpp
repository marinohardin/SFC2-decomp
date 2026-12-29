// Unit:      unsorted/nAsyncMapProcedures__tProcessMap_005B2773.cpp
// Functions: 0x005b2773 to 0x005b2773, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/nAsyncMapProcedures__tProcessMap.h"
#include "unsorted/fn_005b778b_owner.h"

// FUNCTION: STARFLEETOP 0x005b2773
void nAsyncMapProcedures::tProcessMap::fn_005b2773( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	( (fn_005b778b_owner*)field_44 )->fn_005b778b();
}
