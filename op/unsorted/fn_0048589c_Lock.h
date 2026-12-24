//	fn_0048589c_Lock.h: the value and its tOptex that 0x0048589c constructs.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0048589c_Lock_h
#define fn_0048589c_Lock_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a locked value; no name for the class is recovered. tState_SupplyDock holds two
// members with a tOptex at +0x4.
class fn_0048589c_Lock
{
public:
	fn_0048589c_Lock();

	// HYPOTHESIS: the member's type and meaning are not recovered.
	long m00;
	tOptex m04;
};

#endif // fn_0048589c_Lock_h
