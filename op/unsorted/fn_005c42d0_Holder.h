//	unsorted/fn_005c42d0_Holder.h
//
//	The function of this class is in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c42d0_Holder_h )
#define fn_005c42d0_Holder_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the optex sits at offset 4 and the value
// read under the lock at offset 0x2dc.
class fn_005c42d0_Holder
{
public:
	int FUN_005c42d0();

	int		m00;
	tOptex	m04;
	char	pad[0x2dc - 4 - sizeof(tOptex)];
	int		m2dc;
};

#endif
