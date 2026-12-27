//	fn_005f10f4_owner.h: the view of the log-on controller that returns the character it holds.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005f10f4_owner_h
#define fn_005f10f4_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owner is unknown; a lock at +0x118 guards the bytes at +0xc.
class fn_005f10f4_owner
{
public:
	unsigned char* fn_005f10f4();

	char			pad00[0xc];
	unsigned char	m_0c[0x118 - 0xc];
	tOptex			m_118;
};

#endif	// fn_005f10f4_owner_h
