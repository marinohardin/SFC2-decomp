//	unsorted/fn_00555759_owner.h
//
//	The owner of 0x00555759 and 0x005557ab, which are in unsorted/fn_00555759.cpp.

#if !defined( fn_00555759_owner_h )
#define fn_00555759_owner_h

#include "unsorted/tClientCharacter.h"

// HYPOTHESIS: the owner is unrecovered; it holds a tClientCharacter at +0x10 and assigns to it.
class fn_00555759_owner {
public:
	void fn_00555759(const tObject_00543551 *source);
	void fn_005557ab(const tClientCharacter &other);
	char m_00[0x10];
	tClientCharacter m_10;
};

#endif
