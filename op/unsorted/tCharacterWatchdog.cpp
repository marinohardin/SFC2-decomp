// Unit:      unsorted/tCharacterWatchdog.cpp
// Functions: 0x0059c489 to 0x0059c57a, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tCharacterRelayS.h"

#include "unsorted/tCharacterWatchdog.h"










// The class is in the header above; empty lines keep the line numbers.

#include "unsorted/fn_004bd431_Object.h"

// HYPOTHESIS: a global object that nothing else refers to; its name is not known.
// FUNCTION: STARFLEETOP 0x0059c47d _$E22
fn_004bd431_Object g_0059c47d_object;

// FUNCTION: STARFLEETOP 0x0059c489
tCharacterWatchdog::tCharacterWatchdog()
	: tServerWatchdog( "CharacterServer", typeid( tCharacterRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x0059c553
// FUNCTION: STARFLEETOP 0x0059c56f
tCharacterWatchdog::~tCharacterWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x0059c57a
void* tCharacterWatchdog::fn_0059c57a( void )
{
	return new tCharacterRelayS;
}
