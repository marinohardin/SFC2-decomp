//	fn_005f105c_owner.h: the view of the log-on controller that reads its two result words.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005f105c_owner_h
#define fn_005f105c_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; a lock at +0x118 guards the words at +0x104 and +0x108.
class fn_005f105c_owner
{
public:
	long fn_005f105c();
	long fn_005f107f();

	char	pad00[0x104];
	long	m_104;
	long	m_108;
	char	pad10c[0x118 - 0x10c];
	tOptex	m_118;
};

#endif	// fn_005f105c_owner_h
