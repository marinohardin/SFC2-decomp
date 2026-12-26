//	unsorted/fn_005c46f4_Holder.h
//
//	The function of this class is in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c46f4_Holder_h )
#define fn_005c46f4_Holder_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the float read under the lock sits at
// offset 0x338.
class fn_005c46f4_Holder
{
public:
	float FUN_005c46f4();

	int		m00;
	tOptex	m04;
	char	pad[0x338 - 4 - sizeof(tOptex)];
	float	m338;
};

#endif
