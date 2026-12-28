//	fn_00585b42_owner.h: the class of 0x00585b42, a guarded int at +0x168.
// Evidence:  its use of the lock at +0 (original name and file unknown)

#ifndef fn_00585b42_owner_h
#define fn_00585b42_owner_h 1

#include "Common/Thread/Optex.h"

class fn_00585b42_owner {
public:
	int fn_00585b42();
	tOptex fAccess;
	char fn_00585b42_pad0[0x168 - sizeof(tOptex)];
	int fValue;
};

#endif	// fn_00585b42_owner_h
