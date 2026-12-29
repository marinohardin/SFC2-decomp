#include "unsorted/tSpeedGauge.h"

// HYPOTHESIS: returns the new gauge; the bytes leave it in eax and would be the same for void.
// FUNCTION: STARFLEETOP 0x004c444a
tSpeedGauge *fn_004c444a()
{
	return new tSpeedGauge;
}
