//	fn_006ced70_owner.h: shared by fn_006CE000.cpp and fn_006E7000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006ced70_owner_h
#define fn_006ced70_owner_h 1

#include "unsorted/WONAPI__SocketOp.h"

// HYPOTHESIS: the owner's class and the pointed-at class are unknown; the object is counted at +4.
class fn_006ced70_owner
{
public:
	WONAPI::SmartPtr< fn_0046de63_Object > fn_006ced70();

	char pad_00[0x68];
	fn_0046de63_Object* field_68;
};

#endif
