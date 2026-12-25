// Unit:      unsorted/fn_005A5677.cpp
// Functions: 0x005a5677 to 0x005a5774, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/DataHandler.h"
#include "unsorted/nAsyncNewsProcedures__tInitialize.h"

// HYPOTHESIS: the relay is a data handler; slot 7 registers its name with the switch and returns
// its address, which this callback drops.
// FUNCTION: STARFLEETOP 0x005a5774
void nAsyncNewsProcedures::tInitialize::fn_005a5774( const nDataStore::tBuffer* buffer )
{
	reinterpret_cast<nSwitch::tDataHandler*>( fRelay )->fn_slot7();
}
