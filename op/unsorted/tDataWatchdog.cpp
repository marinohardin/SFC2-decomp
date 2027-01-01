// Unit:      unsorted/tDataWatchdog.cpp
// Functions: 0x005a4d65 to 0x005a4e56, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tDataValidatorS.h"

#include "unsorted/tDataWatchdog.h"

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005a4d59 _$E22
fn_004bd431_Object g_005a4d59_object;





// The class is in the header above; empty lines keep the line numbers.

// FUNCTION: STARFLEETOP 0x005a4d65
tDataWatchdog::tDataWatchdog()
	: tServerWatchdog( "DataServer", typeid( tDataValidatorS ) )
{
}

// FUNCTION: STARFLEETOP 0x005a4e2f
// FUNCTION: STARFLEETOP 0x005a4e4b
tDataWatchdog::~tDataWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005a4e56
void* tDataWatchdog::fn_005a4e56( void )
{
	return new tDataValidatorS;
}
