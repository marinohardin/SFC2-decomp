//	fn_0053106a_owner.h: the class of 0x0053106a.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0053106a_owner_h
#define fn_0053106a_owner_h 1

#include "Tiger/tstring.h"

// HYPOTHESIS: an owner with a string at +8; the class is unknown.
class fn_0053106a_owner
{
public:
	void fn_0053106a(const tString &s);

	char	pad00[0x8];
	tString	m_8;
};

#endif	// fn_0053106a_owner_h
