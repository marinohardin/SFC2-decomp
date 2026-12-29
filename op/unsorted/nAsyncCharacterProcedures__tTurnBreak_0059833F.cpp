// Unit:      unsorted/nAsyncCharacterProcedures__tTurnBreak_0059833F.cpp
// Functions: 0x0059833f to 0x0059833f, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/nAsyncCharacterProcedures__tTurnBreak.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Switch/Switch.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_00598e8d_owner.h"
#include "unsorted/tAddressMgr.h"
#include "unsorted/tCurrentTime.h"

// The callback for the turn announcement: keeps it, tells the database and hands the turn to the
// controller.
// HYPOTHESIS: 0x0055e60f and 0x0055f269 are folded accessors, known in the symbol table under other
// classes; they return the announcement's clock and its turn.
// FUNCTION: STARFLEETOP 0x0059833f
void nAsyncCharacterProcedures::tTurnBreak::fn_0059833f( const nDataStore::tBuffer* pBuffer )
{
	nDataStore::tInput input( pBuffer );
	input >> field_4c;
	fn_00719050();

	field_1c->fn_00714000( tAddressMgr::Instance()->fn_005d2d7e().Get(), 0x11, NULL );
	( (fn_00598e8d_owner*)field_48 )->fn_00598eaa( (void*)( (tCurrentTime*)( (c_00427db2*)&field_4c )->fn_0055e60f() )->fn_0055f269() );
}
