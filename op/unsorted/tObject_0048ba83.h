//	tObject_0048ba83.h: the object the fleet panel creates once and keeps at +0xd8.
// Evidence:  its constructor (0x0048ba83) and its callers (original name and file unknown)

#ifndef tObject_0048ba83_h
#define tObject_0048ba83_h 1

#include "unsorted/tValueBase.h"

// HYPOTHESIS: a 0x158-byte object the panel creates once; its constructor is 0x0048ba83.
class tObject_0048ba83
{
public:
	tObject_0048ba83();
	~tObject_0048ba83();	// 0x0048bbac
	// HYPOTHESIS: no arguments; called once per interval by 0x0048c418.
	void fn_0048bc40();

	// The constructor binds each of the six pairs to two numbered control names.
	tValue<long> field_0x0[6];
	tValue<long> field_0xa8[6];
	// HYPOTHESIS: a double the constructor clears; its meaning is not known.
	double field_0x150;
};

#endif // tObject_0048ba83_h
