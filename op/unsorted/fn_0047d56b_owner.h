//	fn_0047d56b_owner.h: the view of the object fn_0047d56b works on.
// Evidence:  calls (class and original file unknown)

#ifndef fn_0047d56b_owner_h
#define fn_0047d56b_owner_h 1

#include "Common/Thread/ThreadPool.h"

// HYPOTHESIS: the owner is unknown; only the floats and dwords at +0xe28 and +0xe2c are evidenced.
class fn_0047d56b_owner
{
public:
	void fn_0047d56b();

	char	pad00[0xe28];
	float	m_e28;
	int32u	m_e2c;
};

#endif // fn_0047d56b_owner_h
