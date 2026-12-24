//	fn_005e4942_owner.h
//
#if !defined( fn_005e4942_owner_h )
#define fn_005e4942_owner_h

#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the owner is a record whose members are copied one by one (an assignment
// operator); the layout is read from the copies, the types are guesses.
class fn_005e4942_owner
{
public:
	fn_005e4942_owner *fn_005e4942(const fn_005e4942_owner *other);

	char pad00[0x8];
	int m_8;
	char m_c;
	int m_10;
	int m_14;
	tHexPoint m_18;
	int m_2c;
	char pad30[0x40 - 0x30];
	char m_40;
	int m_44;
	int m_48;
	int m_4c;
	int m_50;
	char pad54[0x58 - 0x54];
	int m_58;
	char m_5c;
	int m_60;
};

#endif
