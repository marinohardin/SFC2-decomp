//	unsorted/fn_005c4319_Holder.h
//
//	The function of this class is in unsorted/fn_005C4000.cpp.

#if !defined( fn_005c4319_Holder_h )
#define fn_005c4319_Holder_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the optex sits at offset 4 and the float
// value read under the lock at offset 0x2ac.
class fn_005c4319_Holder
{
public:
	float FUN_005c4319();

	int		m00;
	tOptex	m04;
	char	pad[0x2ac - 4 - sizeof(tOptex)];
	float	m2ac;
};

#endif
