//	fn_00585802_owner.h: the class of 0x00585802, a guarded int at +0x164.
// Evidence:  its use of the lock at +0 (original name and file unknown)

#ifndef fn_00585802_owner_h
#define fn_00585802_owner_h 1

#include "Common/Thread/Optex.h"

class fn_00585802_owner {
public:
	int fn_00585802();
	tOptex fAccess;
	char fn_00585802_pad0[0x164 - sizeof(tOptex)];
	int fValue;
};

#endif	// fn_00585802_owner_h
