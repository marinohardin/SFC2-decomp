//	fn_00432316_owner.h: the class of 0x00432316, the network time.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00432316_owner_h
#define fn_00432316_owner_h 1

#include "unsorted/tNetControl.h"

// HYPOTHESIS: the owner is tNetControl itself: the function reads that class's fields through ecx.
// It is not in tNetControl.h because other units declare 0x00432316 as a free function, and the
// cast of that name in tNetControl_00434289.cpp's 0x00434439 does not compile beside a member.
class fn_00432316_owner : public tNetControl
{
public:
	unsigned long fn_00432316();
};

#endif	// fn_00432316_owner_h
