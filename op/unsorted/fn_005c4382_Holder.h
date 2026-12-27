//	unsorted/fn_005c4382_Holder.h
//
//	The function of this class is in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c4382_Holder_h )
#define fn_005c4382_Holder_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the optex sits at offset 4 and the int
// value read under the lock at offset 0x314.
class fn_005c4382_Holder
{
public:
	int FUN_005c4382();

	int		m00;
	tOptex	m04;
	char	pad[0x314 - 4 - sizeof(tOptex)];
	int		m314;
};

#endif
