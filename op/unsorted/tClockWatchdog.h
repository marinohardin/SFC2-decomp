//	tClockWatchdog.h: tClockWatchdog.

#if !defined( tClockWatchdog_h )
#define tClockWatchdog_h

#include "unsorted/tServerWatchdog.h"

class fn_005c64b0_owner;

// Name from the exe's RTTI (.?AVtClockWatchdog@@, derived from tServerWatchdog). It adds no member.
class tClockWatchdog : public tServerWatchdog
{
public:
	tClockWatchdog();
	virtual ~tClockWatchdog();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tClockWatchdog* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005c7d1a fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005c64b0_owner *fn_005c7d1a();
};

#endif
