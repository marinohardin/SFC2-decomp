//	fn_006deec0_owner.h: shared by fn_006DE000.cpp, fn_006E6000.cpp and fn_006E7000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006deec0_owner_h
#define fn_006deec0_owner_h 1

#include "unsorted/fn_006d0110_owner.h"

// HYPOTHESIS: the owner of 0x006deec0 is unknown; the offset 0x80 is the only evidence, and also
// the only evidence that 0x006e7160 is a member of the same class.
class fn_006deec0_owner
{
public:
	void fn_006deec0(int a1, int a2);
	int fn_006e13f0(int a1, int a2);
	void fn_006e7160(int a1);

	char	pad00[0x80];
	fn_006d0110_owner*	m_80;
};

#endif
