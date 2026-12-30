//	tShuttleButton.h: tShuttleButton, an image button of the shuttle panel.
// Evidence:  class (RTTI: tShuttleButton is a tVarImageBtn; type descriptor 0x00855960, vftables
// 0x007a60ec and 0x007a60e0 for the tVisNotifiee part at +0x110; original file unknown)

#ifndef tShuttleButton_h
#define tShuttleButton_h 1

#include "unsorted/tVarImageBtn.h"

class tShuttleBaySystem;
class tSFCRadio;

// The constructor (0x004d6c35) runs tVarImageBtn's (0x004c98c6), clears +0x18c and +0x184 and
// stores both vftables. No destructor of its own: its deleting destructor is tVariableBtn's
// (0x004d5068, which calls tVarImageBtn's destructor directly). Object size 0x190 (RTTI estimate,
// and the highest member slot 42 reads).
// Slot n of the vftable is vfunction(n+1). tVarImageBtn declares slot 47 as vfunction48
// (0x004d4de4, in tVarImageBtn.h), which vfunction48 below overrides, as tRepairBtn's slot 47
// does.
class tShuttleButton : public tVarImageBtn
{
public:
	tShuttleButton();	// 0x004d6c35
	// 0x004d6c5f (slot 47, ret 4): clears field_70 and field_17c, then runs tVarImageBtn's slot
	// 47 (0x004d4de4) with the argument.
	virtual void vfunction48( int arg );
	// 0x004d6cbb (slot 42): while field_70 is clear and field_184 is set, acts on field_184 and
	// field_18c by field_180 and field_188, sets field_70 to 1 (else clears it), then calls slot
	// 41 and 0x0045f4c2.
	// HYPOTHESIS: tControl's slot 42 takes a tPoint; the body reads no argument.
	virtual void vfunction43( tPoint pt );
	// HYPOTHESIS: an inline setter: 0x00492858 holds five copies of its body. The original name is
	// not known.
	void fn_inline_setItem( tShuttleBaySystem *system, int item );

	// HYPOTHESIS: a mode; slot 42 takes one branch when it is 0 and another otherwise.
	int field_180;
	// The ship's shuttle bay, which 0x00492858 stores: slot 42 writes field_188 to its field_4c8,
	// reads its field_4cc and calls its slot 121 with field_188 - 5. The constructor clears it.
	tShuttleBaySystem *field_184;
	// HYPOTHESIS: the kind of shuttle; slot 42 tests it for 1 to 3.
	int field_188;
	// The panel's group "ShuttleCommands", which 0x004926b9 stores: slot 42 calls its slot 40 with
	// a button's number. The constructor clears it.
	tSFCRadio *field_18c;
};

inline void tShuttleButton::fn_inline_setItem( tShuttleBaySystem *system, int item )
{
	field_184 = system;
	field_188 = item;
}

typedef char tShuttleButton_size_is_0x190[ sizeof( tShuttleButton ) == 0x190 ? 1 : -1 ];

#endif	// tShuttleButton_h
