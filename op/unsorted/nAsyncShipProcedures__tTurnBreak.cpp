// Unit:      unsorted/nAsyncShipProcedures__tTurnBreak.cpp

#include "unsorted/nAsyncShipProcedures__tTurnBreak.h"
#include "Common/DataStore/DataStoreInput.h"
#include "unsorted/c_00546027.h"
#include "unsorted/fn_0054f4d9_owner.h"
#include "unsorted/fn_0058eab0_owner.h"

// MATCH-ONLY: the body is empty on purpose; the bytes are the compiler's own member and base
// destruction, as in 0x00589a43.
// FUNCTION: STARFLEETOP 0x00589595
// FUNCTION: STARFLEETOP 0x005895b1
nAsyncShipProcedures::tTurnBreak::~tTurnBreak()
{
}

// HYPOTHESIS: the callback for the turn announcement: sets the time of the procedure and of the
// relay, then has the relay take the ship and fighter entries that are new by then.
// MATCH-ONLY: the cast reaches the folded getter under the name the symbol table has (0x0055e60f).
// FUNCTION: STARFLEETOP 0x00589610
void nAsyncShipProcedures::tTurnBreak::fn_00589610( const nDataStore::tBuffer* buffer )
{
	nDataStore::tInput input( buffer );
	input >> field_78;

	fn_00719050();

	field_48 = *(const tCurrentTime*)( (c_00427db2&)field_78 ).fn_0055e60f();
	( (fn_0058eab0_owner*)field_44 )->fn_0058e9e7( field_48 );
	( (fn_0058eab0_owner*)field_44 )->fn_0058ed28();
	fn_005896a0();
	fn_005897d4();
}

// MATCH-ONLY: the cast names the class 0x0054f4d9 is claimed on.
// FUNCTION: STARFLEETOP 0x00589698
void nAsyncShipProcedures::tTurnBreak::vfunction5()
{
	( (fn_0054f4d9_owner*)&field_78 )->fn_0054f4d9();
}
