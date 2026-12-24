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
	void fn_005a8373();
	void fn_005a83bb();
	// HYPOTHESIS: the two pairs below may belong to classes derived from this one; each takes
	// the optex, calls FUN_005c427c and then its second function on the same object.
	void fn_0058f952();
	void fn_0058f99e();
	void fn_0059b8c6();
	void fn_0059b90e();

	int		m00;
	tOptex	m04;
};

#endif // fn_005c427c_Owner_h
