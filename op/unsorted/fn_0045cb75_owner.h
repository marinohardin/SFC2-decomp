//	fn_0045cb75_owner.h: the class of 0x0045cb75, the insertion at the end of a vector.
// Evidence:  calls (original name and file unknown)

#ifndef fn_0045cb75_owner_h
#define fn_0045cb75_owner_h 1

#include "unsorted/tNetMsg_kCreateShipFromSpec.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0045cb75_owner
{
public:
	int fn_0045cb75(int a1);
	int fn_0045cca4(tNetMsg_kCreateShipFromSpec* _P, unsigned int _M, int a3);

	char	pad00[0x8];
	tNetMsg_kCreateShipFromSpec*	m_8;
};

#endif	// fn_0045cb75_owner_h
