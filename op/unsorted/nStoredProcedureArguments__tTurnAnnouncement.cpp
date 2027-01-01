// Unit:      unsorted/nStoredProcedureArguments__tTurnAnnouncement.cpp
// Functions: 0x0054f3ba to 0x0054f495, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// MATCH-ONLY: tInput::Get is called out of line (0x0042a309).
#define DATASTORE_OUT_OF_LINE_GET
#include "Common/DataStore/DataStoreInput.h"
#include "Common/DataStore/DataStoreOutput.h"
#include "unsorted/nStoredProcedureArguments__tTurnAnnouncement.h"

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// nothing names the object or its class.
// FUNCTION: STARFLEETOP 0x0054f3ae
void fn_0054f3ae()
{
	atexit( fn_004bd431 );
}

using namespace nStoredProcedureArguments;

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054f3ba
void tTurnAnnouncement::StreamIn( nDataStore::tInput& input )
{
	input >> field_0c >> field_3c;
}

// FUNCTION: STARFLEETOP 0x0054f3df
void tTurnAnnouncement::StreamOut( nDataStore::tOutput& output ) const
{
	output << field_0c << field_3c;
}

}

// FUNCTION: STARFLEETOP 0x0054f40b
tTurnAnnouncement::tTurnAnnouncement()
{
}

// FUNCTION: STARFLEETOP 0x0054f444 ??_GtTurnAnnouncement@nStoredProcedureArguments@@UAEPAXI@Z

// The implicit destructor: the class declares none.
// FUNCTION: STARFLEETOP 0x0054f460 ??1tTurnAnnouncement@nStoredProcedureArguments@@UAE@XZ

namespace nStoredProcedureArguments
{

// FUNCTION: STARFLEETOP 0x0054f495
tTurnAnnouncement::tTurnAnnouncement( const tCurrentTime& time, bool flag )
	: field_0c( time ), field_3c( flag )
{
}

}
