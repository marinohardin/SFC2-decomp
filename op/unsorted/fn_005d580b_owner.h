//	fn_005d580b_owner.h: the object 0x005d580b works on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_005d580b_owner_h
#define fn_005d580b_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: class and member names are not recovered; the object is a tOptex with a member at
// +0x64 whose address is taken under the lock.
class fn_005d580b_owner : public tOptex
{
public:
	int*		fn_005d580b();

	char		pad0[0x64 - sizeof(tOptex)];
	int			field_64;
};

#endif	// fn_005d580b_owner_h
