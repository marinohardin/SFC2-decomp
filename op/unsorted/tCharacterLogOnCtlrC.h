//	unsorted/tCharacterLogOnCtlrC.h: tCharacterLogOnCtlrC, the metaclient's log-on controller.
//	Its functions are in unsorted/tCharacterLogOnCtlrC.cpp.

#if !defined( tCharacterLogOnCtlrC_h )
#define tCharacterLogOnCtlrC_h

#include "Common/BaseTypes.h"
#include "Common/Object.h"
#include "Common/Thread/Optex.h"
#include "unsorted/tClientCharacter.h"

class tRelay;

// Name and base from the exe's RTTI; its vtable 0x007b5520 has tObject's two slots, the scalar
// deleting destructor 0x005f0e9f and tObject's CheckIntegrity (0x00637810). The constructor is
// 0x005f0e21, the destructor 0x005f0ebb.
// The destructor shows the members: a pointer deleted under the optex at +0x118, and the
// tClientCharacter at +0xc.
// HYPOTHESIS: the pointer is typed as tRelay (only its virtual destructor is used); the bytes
// from +0x104 are not recovered; the size is the end of the optex, which no allocation confirms.
class tCharacterLogOnCtlrC : public tObject
{
public:
	tCharacterLogOnCtlrC();
	virtual ~tCharacterLogOnCtlrC();

protected:
	tRelay*				field_8;
	tClientCharacter	field_c;
	int8u				field_104[0x118 - 0x104];
	tOptex				field_118;
};

typedef char tCharacterLogOnCtlrC_size_is_0x12c[sizeof(tCharacterLogOnCtlrC) == 0x12c ? 1 : -1];

#endif
