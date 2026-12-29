//	fn_007221c0_owner.h: the access pointer whose destructor is 0x007221c0.
//	Used by unsorted/fn_00722000.cpp and Switch/SwitchDirectory.cpp.

#if !defined( fn_007221c0_owner_h )
#define fn_007221c0_owner_h

#include "Common/Thread/Optex.h"

class fn_007221c0_node
{
public:
	int f00;
	tOptex fOptex;
};

class fn_007221c0_owner
{
public:
	~fn_007221c0_owner();

	tOptex fOptex;
	int f14;
	fn_007221c0_node* f18;
};

#endif
