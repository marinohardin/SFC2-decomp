// Unit:      unsorted/tChatWatchdog.cpp
// Functions: 0x005cb3c5 to 0x005cb4b6, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/fn_005cae00_owner.h"

// The class is in unsorted/tChatRelayS.cpp; the constructor needs only its typeid.
class tChatRelayS;

#include "unsorted/tChatWatchdog.h"










// The class is in the header above; empty lines keep the line numbers.

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cb3b9
void fn_005cb3b9()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cb3c5
tChatWatchdog::tChatWatchdog()
	: tServerWatchdog( "ChatServer", typeid( tChatRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005cb48f
// FUNCTION: STARFLEETOP 0x005cb4ab
tChatWatchdog::~tChatWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005cb4b6
fn_005cae00_owner *tChatWatchdog::fn_005cb4b6()
{
	return new fn_005cae00_owner;
}
