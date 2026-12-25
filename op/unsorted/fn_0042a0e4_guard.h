#if !defined( fn_0042a0e4_guard_h )
#define fn_0042a0e4_guard_h

#include "Common/Thread/Optex.h"

// MATCH-ONLY: tOptex::tGuard, for the units that call its constructor out of line (0x0042a0e4);
// Optex.h defines it inline and VC6 would expand it.
class fn_0042a0e4_guard : public tOptex::tGuard
{
public:
	fn_0042a0e4_guard( tOptex* optex );
};

#endif
