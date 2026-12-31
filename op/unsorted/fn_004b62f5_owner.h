//	fn_004b62f5_owner.h: the class 0x004b62f5 is claimed on, a view of the tactical interface.
// Evidence:  calls (original name and file unknown)

#ifndef fn_004b62f5_owner_h
#define fn_004b62f5_owner_h 1

#include "Tiger/tstring.h"
#include "unsorted/tValueI.h"

// HYPOTHESIS: the owner is unknown; the notifying string at +0x1a8 is the only evidence.
class fn_004b62f5_owner
{
public:
	void fn_004b62f5(const char * a1);

	char	pad00[0x1a8];
	tValueI< tString >	m_1a8;
};

#endif	// fn_004b62f5_owner_h
