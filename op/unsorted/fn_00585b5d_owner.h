//	fn_00585b5d_owner.h: the class of 0x00585b5d, a guarded int at +0x16c.
// Evidence:  its use of the lock at +0 (original name and file unknown)

#ifndef fn_00585b5d_owner_h
#define fn_00585b5d_owner_h 1

#include "Common/Thread/Optex.h"

class fn_00585b5d_owner {
public:
	int fn_00585b5d();
	tOptex fAccess;
	char fn_00585b5d_pad0[0x16c - sizeof(tOptex)];
	int fValue;
};

#endif	// fn_00585b5d_owner_h
