//	unsorted/tCharacterLogOnCtlrC.h: tCharacterLogOnCtlrC, the metaclient's log-on controller.
//	Its functions are in unsorted/tCharacterLogOnCtlrC.cpp.

#if !defined( tCharacterLogOnCtlrC_h )
#define tCharacterLogOnCtlrC_h

#include <string>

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
// from +0x104 are not recovered. 0x00478792 allocates 0x130 bytes, four more than the end of the
// optex; what they hold is not known.
class tCharacterLogOnCtlrC : public tObject
{
public:
	tCharacterLogOnCtlrC();
	virtual ~tCharacterLogOnCtlrC();

	// HYPOTHESIS: a member of this class, as 0x00478792 calls it on the object it creates, with two
	// strings and a number of the character, the CD key and a double; the return type is not known.
	void fn_005f0fcf( const std::string& a1, const std::string& a2, const std::string& a3, int a4, double a5 );

	// HYPOTHESIS: 0x0047e561 calls the next two on the same object: the first with two strings of the
	// character, two empty ones and a double; the second returns the double it compares with zero.
	void fn_005f0f42( const std::string& a1, const std::string& a2, const std::string& a3, const std::string& a4, double a5 );
	double fn_005f10a2();

protected:
	tRelay*				field_8;
	tClientCharacter	field_c;
	int8u				field_104[0x118 - 0x104];
	tOptex				field_118;
	int8u				field_12c[0x130 - 0x12c];
};

typedef char tCharacterLogOnCtlrC_size_is_0x130[sizeof(tCharacterLogOnCtlrC) == 0x130 ? 1 : -1];

#endif
