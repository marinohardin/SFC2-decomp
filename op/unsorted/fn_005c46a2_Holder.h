//	unsorted/fn_005c46a2_Holder.h
//
//	The function of this class is in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c46a2_Holder_h )
#define fn_005c46a2_Holder_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the float read under the lock sits at
// offset 0x35c.
class fn_005c46a2_Holder
{
public:
	float FUN_005c46a2();

	int		m00;
	tOptex	m04;
	char	pad[0x35c - 4 - sizeof(tOptex)];
	float	m35c;
};

#endif
