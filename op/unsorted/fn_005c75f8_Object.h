//	fn_005c75f8_Object.h: a pointer guarded by a lock.
// Evidence:  tClockRelayS.cpp's member and fn_005C7000.cpp's destructor copy (original class unknown)

#ifndef fn_005c75f8_Object_h
#define fn_005c75f8_Object_h 1

#include "Common/Thread/Optex.h"

// HYPOTHESIS: the member at tClockRelayS +0x130, a pointer at +0 guarded by the lock at +4.
// fn_005c75f8 takes the lock, ends and deletes the pointee and clears the pointer; the
// destructor, inlined into tClockRelayS's, calls it and then ends the lock. The class, its
// pointee's type and its size beyond the lock are not recovered.
class fn_005c75f8_Object
{
public:
	~fn_005c75f8_Object();
	void fn_005c75f8();

	void*	field_00;
	tOptex	field_04;
};

// 0x005c753e is the out-of-line copy of this destructor, emitted by unsorted/fn_005C7000.cpp;
// unsorted/tClockRelayS.cpp's own copy is 4 bytes longer.
// FUNCTION: STARFLEETOP 0x005c753e
inline fn_005c75f8_Object::~fn_005c75f8_Object()
{
	fn_005c75f8();
}

#endif	// fn_005c75f8_Object_h
