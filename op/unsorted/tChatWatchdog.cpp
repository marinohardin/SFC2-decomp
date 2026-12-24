// Unit:      unsorted/tChatWatchdog.cpp
// Functions: 0x005cb3c5 to 0x005cb4b6, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tServerWatchdog.h"

#include <typeinfo.h>

#include "unsorted/fn_005cae00_owner.h"

// The class is in unsorted/tChatRelayS.cpp; the constructor needs only its typeid.
class tChatRelayS;

// The class adds no member to its base (unsorted/tServerWatchdog.h).
class tChatWatchdog : public tServerWatchdog
{
public:
	tChatWatchdog();
	virtual ~tChatWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005cb4b6 fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005cae00_owner *fn_005cb4b6();
};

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
