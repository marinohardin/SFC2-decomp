#include "unsorted/tVertGauge.h"

// MATCH-ONLY: The deleting destructor needs the empty tVertGauge destructor here.
// Its separate thunk at 0x004c3e84 jumps to tGauge's destructor at 0x004c3f8e.
// FUNCTION: STARFLEETOP 0x004c3e68
tVertGauge::~tVertGauge()
{
}
