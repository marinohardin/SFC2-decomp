// Unit:      unsorted/tMessengerWatchdog.cpp
// Functions: 0x005cf232 to 0x005cf323, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/tMessengerRelayS.h"

// HYPOTHESIS: derived from tServerWatchdog like the other watchdogs; adds no member.
class tMessengerWatchdog : public tServerWatchdog
{
public:
	tMessengerWatchdog();
	virtual ~tMessengerWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005cf323 fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	tMessengerRelayS *fn_005cf323();
};

// FUNCTION: STARFLEETOP 0x005cf232
tMessengerWatchdog::tMessengerWatchdog()
	: tServerWatchdog( "MessengerServer", typeid( tMessengerRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005cf2fc
// FUNCTION: STARFLEETOP 0x005cf318
tMessengerWatchdog::~tMessengerWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005cf323
tMessengerRelayS *tMessengerWatchdog::fn_005cf323()
{
	return new tMessengerRelayS;
}
