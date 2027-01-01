//	fn_006d6780_owner.h: the class of 0x006d6780 and 0x006d67d0, shared by unsorted/fn_006D6000.cpp
//	and unsorted/fn_006D8000.cpp.
// Evidence:  calls (original name and file unknown)

#ifndef fn_006d6780_owner_h
#define fn_006d6780_owner_h 1

#include "unsorted/fn_006d4b60_owner.h"
#include "unsorted/fn_006dcc50_Tree.h"

// HYPOTHESIS: a counted pointer at +0x5c, read and set under the lock at +8, and a tree with a place
// in it, as fn_006d5300_owner of fn_006D5000.cpp has them; whether it is that class is not known.
class fn_006d6780_owner
{
public:
	fn_006d4b60_ref< fn_0046de63_Object > fn_006d6780();
	void fn_006d67d0( fn_0046de63_Object* object );

	char m_00[ 0x8 ];
	CRITICAL_SECTION field_08;
	char m_20[ 0x44 - 0x20 ];
	fn_006dcc50_Tree field_44;
	fn_006dcc50_Tree::iterator field_58;
	fn_006d4b60_ref< fn_0046de63_Object > field_5c;
};

#endif	// fn_006d6780_owner_h
