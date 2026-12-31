#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nSwitch__tRequestWithResponse.h"

#include "unsorted/nStoredProcedureArguments__tRequestAssignCombatDamagePrestige.h"
// The class is in unsorted/nStoredProcedureArguments__tRequestAssignCombatDamagePrestige.h; empty lines keep the line numbers.

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0055559d _$E19
fn_004bd431_Object g_0055559d_object;



// FUNCTION: STARFLEETOP 0x005555a9
void nStoredProcedureArguments::tRequestAssignCombatDamagePrestige::StreamIn( nDataStore::tInput& input )
{
	input >> *(nDataStore::tStreamable*)((char*)this + 0xc);
}

// FUNCTION: STARFLEETOP 0x005555bb
void nStoredProcedureArguments::tRequestAssignCombatDamagePrestige::StreamOut( nDataStore::tOutput& output ) const
{
	output << *(const nDataStore::tStreamable*)((const char*)this + 0xc);
}
