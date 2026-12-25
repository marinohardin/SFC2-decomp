// Unit:      unsorted/fn_005A9C70.cpp
// Functions: 0x005a9c70 to 0x005a9fe1, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Log/LogStream.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/fn_005b789c_owner.h"
#include "unsorted/fn_005b78b9_owner.h"
#include "unsorted/nAsyncMapProcedures__tChangeHexAttribute.h"
#include "unsorted/nStoredProcedureArguments__tMetaMapHexRequest.h"
#include "unsorted/tAddressMgr.h"

// MATCH-ONLY: 0x005a9c70 gets the map's size before the coordinate it compares with it. VC6 does so
// for the arguments of an inline function; the plain comparison gets the coordinate first.
inline bool fn_005a9c70_less( int32u value, int32u limit )
{
	return value < limit;
}

// HYPOTHESIS: the casts: the map controller's width and height are claimed on classes of their
// own, and tAsyncProcedure::fn_00719490 is folded with tThreadPool::GetThreadCount.
// FUNCTION: STARFLEETOP 0x005a9c70
void nAsyncMapProcedures::tChangeHexAttribute::fn_005a9c70( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	tHexPoint position( field_48.fn_0054ed07() );
	if( position.fn_0055f269() >= 0 &&
		fn_005a9c70_less( position.fn_0055f269(), ( (fn_005b789c_owner*)field_44 )->fn_005b789c() ) &&
		position.fn_005e8f21() >= 0 &&
		fn_005a9c70_less( position.fn_005e8f21(), ( (fn_005b78b9_owner*)field_44 )->fn_005b78b9() ) )
	{
		fn_00719050();

		nStoredProcedureArguments::tMetaMapHexRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0xe ), position );
		field_1c->fn_00714020( tAddressMgr::Instance()->GetMapRelayAddress().Get(), 0xb, &request );
	}
	else
	{
		vfunction3();
		nLog::debug << "Throwing out a bad OnChangeHexAttribute request" << nLog::report;
	}
}
