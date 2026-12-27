//	tEconomyWatchdog.h: tEconomyWatchdog.

#if !defined( tEconomyWatchdog_h )
#define tEconomyWatchdog_h

#include "unsorted/tServerWatchdog.h"

// Name from the exe's RTTI (.?AVtEconomyWatchdog@@, derived from tServerWatchdog). It adds no member.
class tEconomyWatchdog : public tServerWatchdog
{
public:
	tEconomyWatchdog();
	virtual ~tEconomyWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005a8deb fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_005a8deb( void );
};

#endif
