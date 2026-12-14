//	unsorted/tClientChatData.h: tClientChatData. Its functions are in unsorted/tClientChatData.cpp.

#if !defined( tClientChatData_h )
#define tClientChatData_h

#include "Common/BaseTypes.h"

// Name from the exe's RTTI, which gives it no base; its vtable 0x007b5860 has the one slot, the
// scalar deleting destructor 0x005f73cb. The constructor is 0x005f733e, the destructor 0x005f73f6.
// HYPOTHESIS: 0x40 bytes by the class recovery; no use in op/ confirms the size, and the members
// are not recovered.
class tClientChatData
{
public:
	tClientChatData();
	virtual ~tClientChatData();

protected:
	int8u	field_4[0x40 - 0x4];
};

typedef char tClientChatData_size_is_0x40[sizeof(tClientChatData) == 0x40 ? 1 : -1];

#endif
