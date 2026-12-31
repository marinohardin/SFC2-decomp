// Unit:      unsorted/twVolume.cpp
// Functions: 0x00620ee0 to 0x00620ee0, 1 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>

#include "Tiger/tsay.h"
#include "Tiger/tstring.h"
#include "Tiger/tgfsys.h"
#include "unsorted/tQueue.h"
#include "Tiger/tFSSession.h"

// MATCH-ONLY: the array's cleanup makes this unit emit the original's instance of ~twVolume,
// claimed below as the compiler writes it. Not a function of the original.
void fn_emit_twVolume_dtor()
{
	twVolume	volumes[2];
}

// FUNCTION: STARFLEETOP 0x00620ee0 ??1twVolume@@QAE@XZ
