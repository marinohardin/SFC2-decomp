//	fn_004321e7_owner.h: the class of 0x004321e7.
// Evidence:  bytes (original name and file unknown)

#ifndef fn_004321e7_owner_h
#define fn_004321e7_owner_h 1

#include "Tiger/tstring.h"

// HYPOTHESIS: only the string's place is known; the function destroys it and nothing else.
class fn_004321e7_owner
{
public:
	void fn_004321e7();

	char	pad00[8];
	tString	m_string;
};

#endif	// fn_004321e7_owner_h
