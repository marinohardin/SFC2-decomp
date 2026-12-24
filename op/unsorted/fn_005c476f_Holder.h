//	unsorted/fn_005c476f_Holder.h
//
//	The function of this class is in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c476f_Holder_h )
#define fn_005c476f_Holder_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the value read under the lock sits at
// offset 0x2f4.
class fn_005c476f_Holder
{
public:
	int FUN_005c476f();

	int		m00;
	tOptex	m04;
	char	pad[0x2f4 - 4 - sizeof(tOptex)];
	int		m2f4;
};

#endif
