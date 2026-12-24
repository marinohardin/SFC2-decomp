//	fn_00586017_owner.h
//
//	The functions of this class are in unsorted/fn_00586000.cpp.
//
#if !defined( fn_00586017_owner_h )
#define fn_00586017_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: one class with a tOptex at +0x0 guarding scalar fields between +0x114 and +0x194; its name and the fields' types are not recovered.
class fn_00586017_owner {
public:
	long fn_00586017();
	long fn_00586032();
	long fn_0058604d();
	long fn_00586068();
	long fn_00586083();
	float fn_0058609e();
	float fn_005860c0();
	float fn_005860e2();
	float fn_00586104();
	long* fn_00586126();
	long fn_00586141();
	long fn_0058615c();
	tOptex fAccess;
	char fn_00586017_pad0[0x114 - sizeof(tOptex)];
	long fValue114;
	long fValue118;
	long fValue11c;
	long fValue120;
	char fn_00586017_pad1[0x134 - 0x124];
	long fValue134;
	float fValue138;
	float fValue13c;
	float fValue140;
	float fValue144;
	char fn_00586017_pad2[0x170 - 0x148];
	long fValue170;
	long fValue174;
	char fn_00586017_pad3[0x194 - 0x178];
	long fValue194;
};

#endif
