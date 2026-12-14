//	tValueBtn.h: tButton, tVisNotifiee and tValueBtn, the bases of tMetaMapControl.
// Evidence:  class (RTTI: tValueBtn is a tButton, tControl, tVisStateObject, tVisObject, tObjBase,
// and a tVisNotifiee, tNotifiee; original file unknown)

#ifndef tValueBtn_h
#define tValueBtn_h 1

#include "Tiger/tstring.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tSpriteCntl.h"
// HYPOTHESIS: tVisNotifiee is declared there for now; it would move to a header of its own.
#include "unsorted/tFleetEntry.h"

struct c_tListBox_Base_Event;

// HYPOTHESIS: the object at tButton +0x74; size and members unknown. 0x0067f090 lies in the SDK
// library range.
class c_tButton_Field74
{
public:
	void fn_0067f090( tVisObject *object, int param_2, int param_3 );
};

// tButton: vftable 0x007a2fc4, size 0x110. RTTI makes it a tControl: the constructor (0x004c1806)
// runs tControl's (0x00684a70), builds the tString at +0xe4 (0x006230d0), clears +0x10c and
// stores the vftable; the destructor (0x004c1847) stores it, destroys the tString (0x00623580)
// and runs tControl's (0x004c0861).
// HYPOTHESIS: it is still declared on tVisObject, filled to tControl's end at +0xe4: on
// tControl, the placeholder slots 37 to 51 that tA3WeaponButton.h declares on tA3WpPnlBtn
// clash with tControl's own (slot 41 returns a pointer) and would move its slot 50.
class tButton : public tVisObject
{
public:
	tButton();	// 0x004c1806
	virtual ~tButton();	// 0x004c1847

	// HYPOTHESIS: tControl's handler (0x00685c80, slot +0x7c) that tButton inherits;
	// tMetaMapControl::vfunction31 (0x005e4470) ends by calling it directly.
	bool vfunction31( c_tListBox_Base_Event *event );

	unsigned char field_64[ 0x74 - 0x64 ];
	// HYPOTHESIS: an object held in place at +0x74; tMetaMapControl::vfunction43 (0x005e4531)
	// calls 0x0067f090 on it with the control, 2 and 0. tControl's tMachine (tVisGroup.h).
	c_tButton_Field74 field_74;
	unsigned char field_75[ 0xe4 - 0x75 ];
	tString field_e4;
	int field_10c;	// HYPOTHESIS: the constructor clears it; its type is not known
};

typedef char tButton_size_is_0x110[ sizeof( tButton ) == 0x110 ? 1 : -1 ];

// tValueBtn: type descriptor 0x00853a08, vftables 0x007a2ef8 (tButton part) and 0x007a2fb8
// (tVisNotifiee part at +0x110). The constructor (0x004c178f) runs tButton's, builds the
// tVisNotifiee part (clears +0x114, a tString at +0x118), the tSpriteCntl at +0x144 (0x00684bb0)
// and clears the word at +0x140. Object size 0x17c: tPushToggle's own member starts there.
// Slot 43 is overridden by 0x00686ef0 (tPoint, ret 4): it steps the state at +0x70 (back to 0
// past field_140), hands the control to tControl's state machine (+0x74, 0x0067f090 with 2 and
// 0), calls slot 41, and gives the tValue<long> at +0x114 (its slot 1) the value of slot 19.
// It is declared once tButton derives from tControl (tControl.h declares slot 43).
class tValueBtn : public tButton, public tVisNotifiee
{
public:
	// HYPOTHESIS: 0x004c178f, out of line.
	tValueBtn();

	// HYPOTHESIS: the rest of the tVisNotifiee part (+0x110 to +0x140), which tFleetEntry.h
	// declares with its vftable alone: tNotifiee's tNotifier pointer at +0x114 (cleared by the
	// constructor) and the tString at +0x118.
	unsigned char field_114[ 0x118 - 0x114 ];
	tString m_s118;
	short field_140;	// the highest state: 0x00686ef0 wraps +0x70 to 0 past it
	tSpriteCntl field_144;	// built by 0x00684bb0
};

typedef char tValueBtn_size_is_0x17c[ sizeof( tValueBtn ) == 0x17c ? 1 : -1 ];

#endif	// tValueBtn_h
