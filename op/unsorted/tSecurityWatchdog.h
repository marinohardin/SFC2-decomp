//	tSecurityWatchdog.h: tSecurityWatchdog.

#if !defined( tSecurityWatchdog_h )
#define tSecurityWatchdog_h

#include "unsorted/tServerWatchdog.h"

class fn_005d0426_owner;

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

#endif
