// Unit:      unsorted/nAsyncMapProcedures__tGetHexForUpdate_005ABEEB.cpp
// Functions: 0x005abeeb to 0x005abfaa, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/nAsyncMapProcedures__tGetHexForUpdate.h"
#include "unsorted/nSwitch__tAddress.h"

// The callback for message 11: keeps the request and asks the address at +0x44 for the same hex.
// MATCH-ONLY: the cast reaches the folded getter 0x00719490 under the name the symbol table has.
// FUNCTION: STARFLEETOP 0x005abeeb
void nAsyncMapProcedures::tGetHexForUpdate::fn_005abeeb( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_48;

	fn_00719050();

	nStoredProcedureArguments::tMetaMapHexRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 12 ), field_48.m_18 );
	field_1c->fn_00714020( field_44.Get(), 0x2a, &request );
}

// The callback for message 12, the hex: passes it on to whoever sent the request kept at +0x48.
// FUNCTION: STARFLEETOP 0x005abfaa
void nAsyncMapProcedures::tGetHexForUpdate::fn_005abfaa( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tMetaMapHexRequest::tMetaMapHexResponse response;
	nDataStore::tInput input( buffer );
	input >> response;

	fn_00719050();

	nSwitch::tRequestWithResponse& request = field_48;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}
