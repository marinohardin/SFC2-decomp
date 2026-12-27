//	tMessengerWatchdog.h: tMessengerWatchdog.

#if !defined( tMessengerWatchdog_h )
#define tMessengerWatchdog_h

#include "unsorted/tServerWatchdog.h"

class tMessengerRelayS;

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

#endif
