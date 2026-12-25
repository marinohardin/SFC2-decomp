//	unsorted/tClientChatData.h: tClientChatData. Its functions are in unsorted/tClientChatData.cpp.

#if !defined( tClientChatData_h )
#define tClientChatData_h

#include "Common/BaseTypes.h"
#include "Common/Thread/Optex.h"
#include "unsorted/fn_005d97a8_object.h"
#include "unsorted/fn_005f745f_object.h"

// Name from the exe's RTTI, which gives it no base; its vtable 0x007b5860 has the one slot, the
// scalar deleting destructor 0x005f73cb. The constructor is 0x005f733e, the destructor 0x005f73f6.
// HYPOTHESIS: the members' types follow fn_005f745f_object, whose members the destructor destroys
// at the same offsets.
class tClientChatData
{
public:
	tClientChatData();
	virtual ~tClientChatData();

protected:
	fn_005f77c6_object	field_4;
	fn_005f7961_object	field_18;
	fn_005d97a8_object	field_2c;
	tOptex				field_40;
};

#endif
