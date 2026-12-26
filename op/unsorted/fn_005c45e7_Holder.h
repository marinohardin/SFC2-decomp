//	fn_005c45e7_Holder.h: the object 0x005c45e7 reads under its optex.
// Evidence:  its own function (original name and file unknown)

#ifndef fn_005c45e7_Holder_h
#define fn_005c45e7_Holder_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the value read under the lock sits at
// offset 0x2d0.
class fn_005c45e7_Holder
{
public:
	int FUN_005c45e7();

	int		m00;
	tOptex	m04;
	char	pad[0x2d0 - 4 - sizeof(tOptex)];
	int		m2d0;
};

#endif // fn_005c45e7_Holder_h
