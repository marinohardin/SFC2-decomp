//	fn_005d479b_owner.h: the guarded value 0x005d479b reads.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d479b_owner_h
#define fn_005d479b_owner_h 1

#include "Common/Thread/ResourceGuard.h"

// HYPOTHESIS: the class is not known; a resource guard at +4 protects the value at +0x1c.
class fn_005d479b_owner
{
public:
	int fn_005d479b();

	char	pad00[0x4];
	tResourceGuard	m_04;
	int		m_1c;
};

#endif	// fn_005d479b_owner_h
