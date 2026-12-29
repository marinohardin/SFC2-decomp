// Unit:      unsorted/nAsyncMapProcedures__tAssignCombatDamagePrestige_005A8F5B.cpp
// Functions: 0x005a8f5b to 0x005a8f5b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Common/DataStore/DataStoreInput.h"
#include "Common/Thread/ThreadPool.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/nAsyncMapProcedures__tAssignCombatDamagePrestige.h"
#include "unsorted/nStoredProcedureArguments__tGetCharactersRequest.h"
#include "unsorted/nStoredProcedureArguments__tRequestAssignCombatDamagePrestige.h"
#include "unsorted/tAddressMgr.h"

// The callback for message 22, the request: it keeps the character's identifier and asks the
// character relay for that character.
// MATCH-ONLY: the casts reach folded getters under the names the symbol table has: the request's
// identifier (+0xc, 0x0055e60f) and the procedure's address (0x00719490).
// FUNCTION: STARFLEETOP 0x005a8f5b
void nAsyncMapProcedures::tAssignCombatDamagePrestige::fn_005a8f5b( const nDataStore::tBuffer* buffer )
{
	nStoredProcedureArguments::tRequestAssignCombatDamagePrestige message;
	nDataStore::tInput input( buffer );
	input >> message;

	fn_00719050();

	field_48 = *(const nDatabase::tID*)( (c_00427db2&)message ).fn_0055e60f();

	nStoredProcedureArguments::tGetCharactersRequest request( (nSwitch::tAddress*)( (tThreadPool*)this )->GetThreadCount(), fn_00719580( 0x17 ), field_48, false );
	field_1c->fn_00714020( tAddressMgr::Instance()->GetCharacterRelayAddress().Get(), 9, &request );
}
