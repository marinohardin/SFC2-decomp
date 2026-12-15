//	tCommandHelmFireProbe.h: tCommandHelmFireProbe, the order to fire a probe.
// Evidence:  class (RTTI: base tShipAction, vftable 0x007b0344; original file unknown)

#ifndef tCommandHelmFireProbe_h
#define tCommandHelmFireProbe_h 1

#include "unsorted/tShipCommand.h"

// 0x14 bytes (slot 1 allocates that much). The constructor 0x005247ee passes 0x11 and its first
// argument to tShipAction's and stores its second at +0x10. Slot 1 (0x0052480f) clones the
// command: it copies +0x4, +0x8, the bytes at +0xc and +0xd and +0x10 into a new object, storing
// tShipAction's vftable and then its own, as the other commands' clones do.
class tCommandHelmFireProbe : public tShipAction
{
public:
	tCommandHelmFireProbe(int param_1, int param_2);	// HYPOTHESIS: the argument types
	virtual int vfunction1();

	int field_10;	// HYPOTHESIS: the type (the constructor's second argument)
};

typedef char tCommandHelmFireProbe_size_is_0x14[sizeof(tCommandHelmFireProbe) == 0x14 ? 1 : -1];

#endif	// tCommandHelmFireProbe_h
