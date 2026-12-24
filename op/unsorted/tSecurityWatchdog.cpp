// Unit:      unsorted/tSecurityWatchdog.cpp
// Functions: 0x005d07ec to 0x005d08dd, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/fn_005d0426_owner.h"

// The class is in unsorted/tSecurityRelayS.cpp; the constructor needs only its typeid.
class tSecurityRelayS;

// HYPOTHESIS: derived from tServerWatchdog like the other watchdogs; adds no member.
class tSecurityWatchdog : public tServerWatchdog
{
public:
	tSecurityWatchdog();
	virtual ~tSecurityWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005d08dd fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005d0426_owner *fn_005d08dd();
};

// FUNCTION: STARFLEETOP 0x005d07ec
tSecurityWatchdog::tSecurityWatchdog()
	: tServerWatchdog( "SecurityServer", typeid( tSecurityRelayS ) )
{
}

// FUNCTION: STARFLEETOP 0x005d08b6
// FUNCTION: STARFLEETOP 0x005d08d2
tSecurityWatchdog::~tSecurityWatchdog()
{
}

// FUNCTION: STARFLEETOP 0x005d08dd
fn_005d0426_owner *tSecurityWatchdog::fn_005d08dd()
{
	return new fn_005d0426_owner;
}
