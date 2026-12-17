// Unit:      unsorted/tArea7Schematic.cpp
// Functions: 0x004a65a7 to 0x004a66e1, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <string.h>

#include "unsorted/tState_Tactical.h"

// HYPOTHESIS: two 0x48-byte panel name buffers, holding "A7_WEAPONS" and "A7_EMPTY" in the image.
extern char g_0084fc78[0x48];
extern char g_0084fcc0[0x48];

// FUNCTION: STARFLEETOP 0x004a6670
void fn_004a6670( const char *name, const char *empty )
{
	strncpy( g_0084fc78, name, sizeof(g_0084fc78) );
	strncpy( g_0084fcc0, empty, sizeof(g_0084fcc0) );
}
