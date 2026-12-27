#if !defined( fn_0071f1d0_guard_h )
#define fn_0071f1d0_guard_h

#include "Common/Thread/Optex.h"

// MATCH-ONLY: tOptex::tGuard with its destructor in view. The original expands that destructor in
// Done only and calls it (0x00429a18) everywhere else in 0x0071f1d0 and 0x0071f3b0; 0x0072dd20
// expands it too.
class fn_0071f1d0_guard
{
public:
	fn_0071f1d0_guard( tOptex* optex ) : fOptex( optex ) { fNeedToLeave = true; fOptex->Enter(); }
	~fn_0071f1d0_guard() { if( fNeedToLeave ) fOptex->Leave(); }

protected:
	bool	fNeedToLeave;
	tOptex*	fOptex;
};

#endif
