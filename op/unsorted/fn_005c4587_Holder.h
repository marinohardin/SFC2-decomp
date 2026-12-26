//	unsorted/fn_005c4587_Holder.h
//
//	The function of this class is in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c4587_Holder_h )
#define fn_005c4587_Holder_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the value read under the lock sits at
// offset 0x2e0.
class fn_005c4587_Holder
{
public:
	int FUN_005c4587();

	int		m00;
	tOptex	m04;
	char	pad[0x2e0 - 4 - sizeof(tOptex)];
	int		m2e0;
};

#endif
