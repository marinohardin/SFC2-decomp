//	unsorted/fn_005c45c7_Holder.h
//
//	The function of this class is in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c45c7_Holder_h )
#define fn_005c45c7_Holder_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the value read under the lock sits at
// offset 0x2cc.
class fn_005c45c7_Holder
{
public:
	int FUN_005c45c7();

	int		m00;
	tOptex	m04;
	char	pad[0x2cc - 4 - sizeof(tOptex)];
	int		m2cc;
};

#endif
