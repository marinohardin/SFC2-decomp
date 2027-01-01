//	fn_00469c0a_owner.h: the message queue at 0x0090dbb0.
// Evidence:  calls (original name and file unknown)

#ifndef fn_00469c0a_owner_h
#define fn_00469c0a_owner_h 1

#include "unsorted/c_0046aa10_msg.h"

// HYPOTHESIS: methods of the unidentified class of the global at 0x0090dbb0, the object held
// in g_0090db44 (only its slot at 0x38 is known), and the flag at 0x0090e004.
class fn_00469c0a_owner
{
public:
	fn_00469c0a_owner();	// 0x00469a13
	bool fn_00469c0a(int *ev);
	bool fn_00469c84(c_0046aa10_message *msg);

	// HYPOTHESIS: a ring of 32 messages, its read and write positions and the number held.
	c_0046aa10_message m_queue[32];
	int m_400;
	int m_404;
	int m_408;
};

#endif	// fn_00469c0a_owner_h
