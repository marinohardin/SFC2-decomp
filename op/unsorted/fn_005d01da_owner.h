//	fn_005d01da_owner.h: shared by unsorted/nAsyncSecurityProcedures__tInitialize_005CF909.cpp and unsorted/fn_005D0000.cpp.

#if !defined( fn_005d01da_owner_h )
#define fn_005d01da_owner_h 1

#include <string>

#include "Common/Thread/Optex.h"
#include "Common/Timer/Timer.h"

class tVerification;

// HYPOTHESIS: the owner is unknown; the timer and its callback are used as tInfoCtlrS uses its
// own, and the optex at +0x20 guards both functions that use them.
class fn_005d01da_owner
{
public:
	// HYPOTHESIS: 0x005d004c is called on the same object just before 0x005d01da.
	void fn_005d004c();
	void fn_005d01da();
	void fn_005d01ff();
	void fn_005d0314( const std::string& text );
	bool fn_005d037d( int a, int b );
	// HYPOTHESIS: 0x005cf599 puts the string it returns in the answer to a challenge request.
	std::string fn_005d024a();

	char	pad00[4];
	tVerification*	m_04;
	char	pad08[0x10];
	tTimer*	m_18;
	tTimer::iTimerCallback*	m_1c;
	tOptex	m_20;
};

#endif
