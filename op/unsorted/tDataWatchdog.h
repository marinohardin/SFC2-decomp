//	tDataWatchdog.h: tDataWatchdog.

#if !defined( tDataWatchdog_h )
#define tDataWatchdog_h

#include "unsorted/tServerWatchdog.h"

// Name from the exe's RTTI (.?AVtDataWatchdog@@, derived from tServerWatchdog). It adds no member.
class tDataWatchdog : public tServerWatchdog
{
public:
	tDataWatchdog();
	virtual ~tDataWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005a4e56 fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_005a4e56( void );
};

#endif
