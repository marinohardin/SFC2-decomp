//	tChatWatchdog.h: tChatWatchdog.

#if !defined( tChatWatchdog_h )
#define tChatWatchdog_h

#include "unsorted/tServerWatchdog.h"

class fn_005cae00_owner;

// The class adds no member to its base (unsorted/tServerWatchdog.h).
class tChatWatchdog : public tServerWatchdog
{
public:
	tChatWatchdog();
	virtual ~tChatWatchdog();
	// HYPOTHESIS: the signature of the base's pure slot 2, which 0x005cb4b6 fills.
	virtual void	vfunction3( void );
	// HYPOTHESIS: vtable slot 3, which makes the object; declared non-virtual, as only its
	// bytes are evidence.
	fn_005cae00_owner *fn_005cb4b6();
};

#endif
