//	fn_005c427c_Owner.h: the object whose optex 0x005c427c takes.
// Evidence:  its own functions (original name and file unknown)

#ifndef fn_005c427c_Owner_h
#define fn_005c427c_Owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the owning class is not recovered; the function enters and leaves the tOptex
// held at offset 4 of its object.
class fn_005c427c_Owner
{
public:
	void FUN_005c427c();
	void FUN_005c23dc();
	void FUN_005c2394();

	int		m00;
	tOptex	m04;
};

#endif // fn_005c427c_Owner_h
