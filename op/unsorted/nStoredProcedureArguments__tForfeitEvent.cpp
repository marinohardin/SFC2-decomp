#include "unsorted/nStoredProcedureArguments__tForfeitEvent.h"
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x005509d6
void fn_005509d6() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x005509e2
void nStoredProcedureArguments::tForfeitEvent::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_1c;
}

// FUNCTION: STARFLEETOP 0x00550a00
void nStoredProcedureArguments::tForfeitEvent::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_1c;
}

// FUNCTION: STARFLEETOP 0x00550a1e
nStoredProcedureArguments::tForfeitEvent::tForfeitEvent()
{
}

// The implicit destructor: the original's stores no vtable pointer, so the class declares none.
// FUNCTION: STARFLEETOP 0x00550a63 ??_GtForfeitEvent@nStoredProcedureArguments@@UAEPAXI@Z

// FUNCTION: STARFLEETOP 0x00550a7f ??1tForfeitEvent@nStoredProcedureArguments@@UAE@XZ

// FUNCTION: STARFLEETOP 0x00550ac3
nStoredProcedureArguments::tForfeitEvent::tForfeitEvent( nDatabase::tID id, int x, int y )
	: field_0c( id ), field_1c( x, y )
{
}
