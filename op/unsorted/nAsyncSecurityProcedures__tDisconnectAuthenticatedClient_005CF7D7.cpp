// Unit:      unsorted/nAsyncSecurityProcedures__tDisconnectAuthenticatedClient_005CF7D7.cpp
// Functions: 0x005cf7d7 to 0x005cf7d7, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/Streamable.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nAsyncSecurityProcedures__tDisconnectAuthenticatedClient.h"
#include "unsorted/nAsyncShipProcedures__tTradeInShip.h"
#include "unsorted/nStoredProcedureArguments__tDisconnectAuthenticatedClient.h"

// FUNCTION: STARFLEETOP 0x005cf7d7
void nAsyncSecurityProcedures::tDisconnectAuthenticatedClient::fn_005cf7d7( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tDisconnectAuthenticatedClient arguments;
	nDataStore::tInput input( buffer );
	input >> arguments;
	fn_00719050();
	// HYPOTHESIS: the relay and the value read are reached through the types their callees are
	// claimed with; neither class is recovered.
	( (nAsyncShipProcedures::tTradeInShip*)field_44 )->fn_005d0311(
		(const nDataStore::tBuffer*)( (c_00427db2*)&arguments )->fn_0055e60f() );
}
