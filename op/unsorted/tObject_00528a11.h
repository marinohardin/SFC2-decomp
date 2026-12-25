//	tObject_00528a11.h: tObject_00528a11, the selector the AI officers read.
// Evidence:  shape (its constructors are in fn_0052887D.cpp; original name and file unknown)

#ifndef tObject_00528a11_h
#define tObject_00528a11_h 1

#include "Tiger/tvectormath.h"

// HYPOTHESIS: the object at 0x35c8 of tAICaptain, 0x24 bytes, called the selector where the
// officers read it; its constructor (0x00528a11) takes nothing and it has no destructor. A
// second constructor (0x00528a23) takes five values; 0x00514f8b copies all 0x24 bytes.
class tObject_00528a11
{
public:
	tObject_00528a11();
// MATCH-ONLY: the copy constructor is 0x00514f8b, claimed as fn_00514f8b_owner's member. Only a
// unit that passes a selector by value asks for this forwarder, so other units' copies keep
// their form. It needs unsorted/fn_00514f8b_owner.h first.
#ifdef tObject_00528a11_COPY_00514f8b
	tObject_00528a11(const tObject_00528a11 &aSource)
	{
		((fn_00514f8b_owner *)this)->fn_00514f8b((const fn_00514f8b_owner *)&aSource);
	}
#endif
	tObject_00528a11(int param_1, int param_2, int param_3, int param_4, char param_5);
	tObject_00528a11(int param_1, int param_2, int param_3, const tPoint3& param_4, char param_5);
	int field_0x0;                          // +0x0
	// HYPOTHESIS: the two values 0x0051e454 passes to the helm officer's 0x005169e0.
	int field_0x4;                          // +0x4
	int field_0x8;                          // +0x8
	int field_0xc;                          // +0xc
	int field_0x10;                         // +0x10
	// HYPOTHESIS: a point, as the third constructor (0x00528a4d) stores it; a tPoint3 member
	// changes the copies in 0x0051e613.
	char field_0x14[0xc];                   // +0x14
	char field_0x20;                        // +0x20
	char field_0x21[0x3];                   // +0x21
};

#endif	// tObject_00528a11_h
