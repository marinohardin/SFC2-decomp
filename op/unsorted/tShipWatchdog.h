//	tShipWatchdog.h: tShipWatchdog.

#if !defined( tShipWatchdog_h )
#define tShipWatchdog_h

#include "unsorted/tServerWatchdog.h"

// Name from the exe's RTTI (.?AVtShipWatchdog@@, derived from tServerWatchdog). It adds no member.
class tShipWatchdog : public tServerWatchdog
{
public:
	tShipWatchdog();
	virtual ~tShipWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x0058fc85 fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_0058fc85( void );
};

#endif
