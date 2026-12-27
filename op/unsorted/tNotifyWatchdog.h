//	tNotifyWatchdog.h: tNotifyWatchdog.

#if !defined( tNotifyWatchdog_h )
#define tNotifyWatchdog_h

#include "unsorted/tServerWatchdog.h"

class fn_005ce1c5_owner;

// Name from the exe's RTTI (.?AVtNotifyWatchdog@@, derived from tServerWatchdog). It adds no member.
class tNotifyWatchdog : public tServerWatchdog
{
public:
	tNotifyWatchdog();
	virtual ~tNotifyWatchdog();
	tNotifyWatchdog* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005ce60d fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005ce1c5_owner *fn_005ce60d();
};

#endif
