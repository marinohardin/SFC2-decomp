// Unit:      unsorted/tMissionMatcherWatchdog.cpp
// Functions: 0x005866fb to 0x005867ec, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

class tMissionMatcherRelayS;
#include "unsorted/fn_00586198_owner.h"

#include "unsorted/tMissionMatcherWatchdog.h"










// The class is in the header above; empty lines keep the line numbers.

#include "unsorted/fn_004bd431_Object.h"
// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x005866ef _$E22
fn_004bd431_Object g_005866ef_object;

// FUNCTION: STARFLEETOP 0x005866fb
tMissionMatcherWatchdog::tMissionMatcherWatchdog()
	: tServerWatchdog( "MissionMatcherServer", typeid( tMissionMatcherRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005867c5
// FUNCTION: STARFLEETOP 0x005867e1
tMissionMatcherWatchdog::~tMissionMatcherWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005867ec
void* tMissionMatcherWatchdog::fn_005867ec( void )
{
	return new fn_00586198_owner;
}
