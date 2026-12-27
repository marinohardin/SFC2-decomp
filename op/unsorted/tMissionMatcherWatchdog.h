//	tMissionMatcherWatchdog.h: tMissionMatcherWatchdog.

#if !defined( tMissionMatcherWatchdog_h )
#define tMissionMatcherWatchdog_h

#include "unsorted/tServerWatchdog.h"

// Name from the exe's RTTI (.?AVtMissionMatcherWatchdog@@, derived from tServerWatchdog). It adds no member.
class tMissionMatcherWatchdog : public tServerWatchdog
{
public:
	tMissionMatcherWatchdog();
	virtual ~tMissionMatcherWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005867ec fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_005867ec( void );
};

#endif
