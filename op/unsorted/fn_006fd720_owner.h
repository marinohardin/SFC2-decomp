//	fn_006fd720_owner.h: the class 0x006fd720 is written on.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006fd720_owner_h
#define fn_006fd720_owner_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: a stand-in that reaches the protected static flag of tOptex.
class fn_006fd720_owner : public tOptex
{
public:
	static void fn_006fd720( bool value );
};

#endif	// fn_006fd720_owner_h
