#include "unsorted/tSFCAppConnector.h"

// HYPOTHESIS: partial body; the original also walks and clears the container at +0x4, clears
// the bytes at +0x40 and +0x41 and destroys a member at +0x2c, whose classes are not declared.
// FUNCTION: STARFLEETOP 0x004cae77
// FUNCTION: STARFLEETOP 0x004cae98
tSFCAppConnector::~tSFCAppConnector()
{
	fn_004cb12a();
}
