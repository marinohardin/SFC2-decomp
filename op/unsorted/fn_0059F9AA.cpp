// Unit:      unsorted/fn_0059F9AA.cpp
// Functions: 0x0059f9aa to 0x0059ff99, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncScoreProcedures__tPlaceBase.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Meta/MetaDatabase/StoredProcedures/ShipProcedures/SellShipRequest.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestPlaceBase.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tObject_0096eca8.h"

// MATCH-ONLY: declared only, so that the destructor is called out of line (0x0053d691).
template<> std::vector<nDatabase::tID>::~vector();

// The callback for message 4, the request to place a base: keeps its two identifiers and its last
// value, and asks for the character the first one names.
// MATCH-ONLY: the request's three getters (0x0055e60f, 0x0055e613, 0x0055e617) and 0x00719490 are
// folded bodies; the casts reach them under the names the symbol table has.
// FUNCTION: STARFLEETOP 0x0059f9aa
void nAsyncScoreProcedures::tPlaceBase::fn_0059f9aa( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRequestPlaceBase request;
	nDataStore::tInput input( buffer );
	input >> request;
	fn_00719050();

	field_48 = *(const nDatabase::tID*)( (c_00427db2*)&request )->fn_0055e60f();
	field_58 = ( (nStoredProcedureArguments::tSellShipRequest*)&request )->fn_0055e613();
	field_68 = ( (tObject_00528ddb*)&request )->fn_0055e617();

	nStoredProcedureArguments::tGetCharactersRequest charactersRequest( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 5 ), field_48, false );
	field_1c->fn_00714020( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x17, &charactersRequest );
}
