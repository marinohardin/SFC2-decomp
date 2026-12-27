//	fn_006deec0_owner.h: an operation that starts others on its socket.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006deec0_owner_h
#define fn_006deec0_owner_h 1

#include "unsorted/fn_006d0110_owner.h"

// HYPOTHESIS: the owner of 0x006deec0 is unknown; the offset 0x80 is the only evidence.
class fn_006deec0_owner
{
public:
	void fn_006deec0(int a1, int a2);
	int fn_006e13f0(int a1, int a2);

	char	pad00[0x80];
	fn_006d0110_owner*	m_80;
};

#endif
