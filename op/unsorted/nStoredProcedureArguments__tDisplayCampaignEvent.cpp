// Unit:      unsorted/nStoredProcedureArguments__tDisplayCampaignEvent.cpp
// Functions: 0x00550721 to 0x0055077d, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <stdlib.h>

#include "unsorted/nStoredProcedureArguments__tDisplayCampaignEvent.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431; nothing names it.
// FUNCTION: STARFLEETOP 0x00550715
void fn_00550715() { atexit( fn_004bd431 ); }

// FUNCTION: STARFLEETOP 0x00550721
nStoredProcedureArguments::tDisplayCampaignEvent::tDisplayCampaignEvent()
	: nDataStore::tStreamable( 0 )
{
	fField0C = 0;
	fField10 = -1;
}

// FUNCTION: STARFLEETOP 0x00550759
nStoredProcedureArguments::tDisplayCampaignEvent::tDisplayCampaignEvent( long field0C, long field10 )
	: nDataStore::tStreamable( 0 )
{
	fField0C = field0C;
	fField10 = field10;
}

// MATCH-ONLY: the original's 11 bytes are a vtable store and the base destructor call, so the body is empty; verified exact.
// FUNCTION: STARFLEETOP 0x0055073d
// MATCH-ONLY: same destructor, body empty in the original.
// FUNCTION: STARFLEETOP 0x0055077d
nStoredProcedureArguments::tDisplayCampaignEvent::~tDisplayCampaignEvent()
{
}
