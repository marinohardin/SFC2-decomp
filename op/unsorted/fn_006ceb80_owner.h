//	fn_006ceb80_owner.h: shared by fn_006CE000.cpp and fn_006E6000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006ceb80_owner_h
#define fn_006ceb80_owner_h 1

#include "unsorted/fn_0046de63_Object.h"

class fn_006cf290_object;
class fn_0046de63_object;
class fn_006cee90_ref;
class fn_006cefc0_ref;

// HYPOTHESIS: the socket that runs the operations; its class is unknown, and it is counted, since
// the operations hold a counted pointer to it.
class fn_006ceb80_owner : public fn_0046de63_Object
{
public:
	int fn_006ceb80(const fn_006cf290_object& address, int a2);
	int fn_006cec70(fn_0046de63_object* data, int a2);
	int fn_006cedb0(fn_0046de63_object* data, int a2);
	int fn_006cee90(fn_006cee90_ref& data, int a2);
	int fn_006cefc0(fn_006cefc0_ref& data, int a2);
};

#endif
