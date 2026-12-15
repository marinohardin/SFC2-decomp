//	tHitNRunBtn.h: tHitNRunBtn, the hit-and-run button of the ship panel.
// Evidence:  class (RTTI: tHitNRunBtn is a tRepairBtn; type descriptor 0x0084ce48, vftables
// 0x007a5f24 and 0x007a5f18 for the part at +0x110; original file unknown)

#ifndef tHitNRunBtn_h
#define tHitNRunBtn_h 1

#include "unsorted/tRepairBtn.h"

// The constructor (0x004d6a84) runs tSystemButton's (0x004d503e), stores both vftables and sets
// tSystemButton's field_184 to 4; the destructor (0x004d6ac6) stores them and jumps to
// tVarImageBtn's (0x004d6dfd). HYPOTHESIS: no members of its own (object size 0x188).
class tHitNRunBtn : public tRepairBtn
{
public:
	tHitNRunBtn();	// 0x004d6a84
	virtual ~tHitNRunBtn();	// 0x004d6ac6; the deleting form is 0x004d6aaa
	// 0x004d6adb (ret 4): hands the control to field_74 (0x0067f090 with 2 and 0), sets
	// field_17c, calls 0x00686080 and slot 41, then, with field_180, gives it to the player's
	// ship (0x008e1060) through its slots.
	virtual void vfunction43( tPoint pt );
};

typedef char tHitNRunBtn_size_is_0x188[ sizeof( tHitNRunBtn ) == 0x188 ? 1 : -1 ];

#endif	// tHitNRunBtn_h
