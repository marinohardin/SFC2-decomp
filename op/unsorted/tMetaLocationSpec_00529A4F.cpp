// Unit:      unsorted/tMetaLocationSpec_00529A4F.cpp
// Functions: 0x00529a4f to 0x00529a4f, 1 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tMetaLocationSpec.h"

// tMetaLocationSpec is declared in unsorted/tMetaLocationSpec.h.

#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x00529a43
void fn_00529a43()
{
	atexit( fn_004bd431 );
}












// The initial values are the SDK's: kAnyTerrainHex for the who flags and kPlayerRaceHex for
// the object flags, as its own source has them.
// FUNCTION: STARFLEETOP 0x00529a4f
tMetaLocationSpec::tMetaLocationSpec() :
	fRange( 0 ),
	fLocationWhoHexFlags( 0x3f ),
	fLocationObjectFlags( 1 )
{
}
