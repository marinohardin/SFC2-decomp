//	fn_005c4607_Holder.h: the object 0x005c4607 reads under its optex.
// Evidence:  its own function (original name and file unknown)

#ifndef fn_005c4607_Holder_h
#define fn_005c4607_Holder_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the value read under the lock sits at
// offset 0x2d4.
class fn_005c4607_Holder
{
public:
	int FUN_005c4607();

	int		m00;
	tOptex	m04;
	char	pad[0x2d4 - 4 - sizeof(tOptex)];
	int		m2d4;
};

#endif // fn_005c4607_Holder_h
