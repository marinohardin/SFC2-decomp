//	tInfoWatchdog.h: tInfoWatchdog.

#if !defined( tInfoWatchdog_h )
#define tInfoWatchdog_h

#include "unsorted/tServerWatchdog.h"

class fn_005d23c3_owner;

// Name from the exe's RTTI (.?AVtInfoWatchdog@@, derived from tServerWatchdog). It adds no member.
class tInfoWatchdog : public tServerWatchdog
{
public:
	tInfoWatchdog();
	virtual ~tInfoWatchdog();
	// MATCH-ONLY: the compiler's deleting destructor, written out as a member.
	tInfoWatchdog* scalar_deleting_destructor( unsigned char flags );
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005d275b fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005d23c3_owner *fn_005d275b();
};

#endif
