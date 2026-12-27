//	tCharacterWatchdog.h: tCharacterWatchdog.

#if !defined( tCharacterWatchdog_h )
#define tCharacterWatchdog_h

#include "unsorted/tServerWatchdog.h"

// Name from the exe's RTTI (.?AVtCharacterWatchdog@@, derived from tServerWatchdog). It adds no member.
class tCharacterWatchdog : public tServerWatchdog
{
public:
	tCharacterWatchdog();
	virtual ~tCharacterWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x0059c57a fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: the body in slot 2 returns the new object, which slot 1 hands back, but the base
	// declares the slot void; so it is defined here under its address.
	void*			fn_0059c57a( void );
};

#endif
