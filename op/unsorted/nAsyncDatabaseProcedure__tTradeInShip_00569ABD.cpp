// Unit:      unsorted/nAsyncDatabaseProcedure__tTradeInShip_00569ABD.cpp
// Functions: 0x00569abd to 0x00569abd, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Meta/MetaDatabase/AsyncDatabaseProcedures/AsyncDBShipProc/AsyncDatabaseProcedure_TradeInShip.h"
#include "Switch/Switch.h"
#include "unsorted/nStoredProcedureArguments__tSellShipRequest__tSellShipResponse.h"
#include "unsorted/nSwitch__tAddress.h"
#include "unsorted/tNotifierAgent.h"
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue, whose name 0x0058c2e1 has

namespace nAsyncDatabaseProcedure
{

// HYPOTHESIS: the callback for the written character: notifies of the character whose ship was
// traded in and answers the request with the ID of that ship.
// MATCH-ONLY: the linker folded the response's getter of the ID at +0x10 with 0x0058c2e1; the cast
// reaches the body under the name that address has. The response's constructor is claimed with an
// integer parameter; it is given the request, as tKillShipsResponse's is.
// FUNCTION: STARFLEETOP 0x00569abd
void tTradeInShip::fn_00569abd( const nDataStore::tBuffer* pBuffer )
{
	fn_00719050();

	tNotifierAgent notifier;
	nDatabase::tDatabaseObject& character = m_c4;
	notifier.fn_005cbbf9( character.GetID() );
	notifier.fn_005cbc48( character.GetID() );

	nSwitch::tRequestWithResponse& request = fRequest;
	nStoredProcedureArguments::tSellShipRequest::tSellShipResponse response( (int32)&request );
	(nDatabase::tID&)( (tMetaClientMapQueue&)response ).fn_0058c2e1() = m_224;
	field_1c->fn_00714020( request.vfunction8().Get(), request.vfunction9(), &response );
}

}
