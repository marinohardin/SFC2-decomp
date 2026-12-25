//	unsorted/fn_00585c60_owner.h
//
//	The functions of this class are in unsorted/fn_00585000.cpp.
//
#if !defined( fn_00585c60_owner_h )
#define fn_00585c60_owner_h

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a class with a tOptex at +0x0 guarding an int at +0x150; its name is not known.
class fn_00585c60_owner {
public:
	int fn_00585c60();
	int fn_00585c7b();
	int fn_00585c96();
	int fn_00585cb1();
	tOptex fAccess;
	char fn_00585c60_pad0[0x148 - sizeof(tOptex)];
	int fValue3;
	int fValue0;
	int fValue;
	int fValue2;
};

#endif
