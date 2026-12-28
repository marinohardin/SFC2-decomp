//	fn_005f1114_owner.h: the view of the log-on controller that sets the double at +0x110.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005f1114_owner_h
#define fn_005f1114_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; a lock at +0x118 guards the double at +0x110.
class fn_005f1114_owner
{
public:
	void fn_005f1114( double value );

	char	pad00[0x110];
	double	m_110;
	tOptex	m_118;
};

#endif // fn_005f1114_owner_h
