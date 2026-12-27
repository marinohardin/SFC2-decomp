//	tDatabaseWatchdog.h: tDatabaseWatchdog.

#if !defined( tDatabaseWatchdog_h )
#define tDatabaseWatchdog_h

#include "unsorted/tServerWatchdog.h"

// Name from the exe's RTTI (.?AVtDatabaseWatchdog@@, derived from tServerWatchdog). It adds no member.
class tDatabaseWatchdog : public tServerWatchdog
{
public:
	tDatabaseWatchdog();
	virtual ~tDatabaseWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x0057621f fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_0057621f( void );
};

#endif
