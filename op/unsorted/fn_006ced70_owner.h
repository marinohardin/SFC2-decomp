//	fn_006ced70_owner.h: the operation whose received data 0x006ced70 hands out.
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
