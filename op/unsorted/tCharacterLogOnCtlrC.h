//	unsorted/tCharacterLogOnCtlrC.h: tCharacterLogOnCtlrC, the metaclient's log-on controller.
//	Its functions are in unsorted/tCharacterLogOnCtlrC.cpp.

#if !defined( tCharacterLogOnCtlrC_h )
#define tCharacterLogOnCtlrC_h

#include "Common/BaseTypes.h"
#include "Common/Object.h"

// Name and base from the exe's RTTI; its vtable 0x007b5520 has tObject's two slots, the scalar
// deleting destructor 0x005f0e9f and tObject's CheckIntegrity (0x00637810). The constructor is
// 0x005f0e21, the destructor 0x005f0ebb.
// HYPOTHESIS: 0x118 bytes by the class recovery; no use in op/ confirms the size, and the
// members are not recovered.
class tCharacterLogOnCtlrC : public tObject
{
public:
	tCharacterLogOnCtlrC();
	virtual ~tCharacterLogOnCtlrC();

protected:
	int8u	field_8[0x118 - 0x8];
};

typedef char tCharacterLogOnCtlrC_size_is_0x118[sizeof(tCharacterLogOnCtlrC) == 0x118 ? 1 : -1];

#endif
