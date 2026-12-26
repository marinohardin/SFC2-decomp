//	fn_00433863_owner.h: the class of 0x00433863.
// Evidence:  bytes (original name and file unknown)

#ifndef fn_00433863_owner_h
#define fn_00433863_owner_h 1

#include "Tiger/tstring.h"

// HYPOTHESIS: only the string's place is known; the function destroys it and nothing else.
class fn_00433863_owner
{
public:
	void fn_00433863();

	char	pad00[4];
	tString	m_string;
};

#endif	// fn_00433863_owner_h
