//	tValueBtn.h: tButton, tVisNotifiee and tValueBtn, the bases of tMetaMapControl.
// Evidence:  class (RTTI: tValueBtn is a tButton, tControl, tVisStateObject, tVisObject, tObjBase,
// and a tVisNotifiee, tNotifiee; original file unknown)

#ifndef tValueBtn_h
#define tValueBtn_h 1

#include "Tiger/tstring.h"
#include "unsorted/tVisObject.h"
#include "unsorted/tSpriteCntl.h"
#include "unsorted/tControl.h"
// HYPOTHESIS: tVisNotifiee is declared there for now; it would move to a header of its own.
#include "unsorted/tFleetEntry.h"

// tButton: vftable 0x007a2fc4, size 0x110. RTTI makes it a tControl: the constructor (0x004c1806)
// runs tControl's (0x00684a70), builds the tString at +0xe4 (0x006230d0), clears +0x10c and
// stores the vftable; the destructor (0x004c1847) stores it, destroys the tString (0x00623580)
// and runs tControl's (0x004c0861). The event handler it inherits is tControl's (0x00685c80):
// tMetaMapControl::vfunction31 (0x005e4470) ends by calling it directly.
class tButton : public tControl
{
public:
	tButton();	// 0x004c1806
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which calls the constructor and expands it
	tButton( fn_eInlineTwin ) { field_10c = 0; }
#endif
	virtual ~tButton();	// 0x004c1847

	tString field_e4;
	int field_10c;	// HYPOTHESIS: the constructor clears it; its type is not known
#if defined( fn_tSystemButton_cpp ) || defined( fn_t2DMapControl_cpp ) || defined( fn_00686000_cpp ) || defined( fn_tValueBtn_cpp ) || defined( fn_tPushRect_cpp )
	// HYPOTHESIS: tButton's override of slot 37; 0x004d4ea2 and t2DMapControl's
	// override (0x004ce80a) call it with the asset.
	// MATCH-ONLY: only its callers and its own unit see it: with it declared everywhere, VC6 compiles
	// 0x0048e7be differently.
	void fn_00686220( tAsset *asset );
#endif
};

typedef char tButton_size_is_0x110[ sizeof( tButton ) == 0x110 ? 1 : -1 ];

// tValueBtn: type descriptor 0x00853a08, vftables 0x007a2ef8 (tButton part) and 0x007a2fb8
// (tVisNotifiee part at +0x110: tNotifiee's tNotifier pointer at +0x114, the tString at
// +0x118). The constructor (0x004c178f) runs tButton's, builds the tVisNotifiee part inline
// (tFleetEntry.h), the tSpriteCntl at +0x144 (0x00684bb0)
// and clears the word at +0x140. Object size 0x17c: tPushToggle's own member starts there.
// Slot 43 is overridden by 0x00686ef0 (tPoint, ret 4): it steps the state at +0x70 (back to 0
// past field_140), hands the control to tControl's state machine (+0x74, 0x0067f090 with 2 and
// 0), calls slot 41, and gives the tValue<long> at +0x114 (its slot 1) the value of slot 19.
// The body is in tValueBtn.cpp.
class tValueBtn : public tButton, public tVisNotifiee
{
public:
	// HYPOTHESIS: 0x004c178f, out of line.
	tValueBtn();
	// 0x004c18a1: stores both vftables, destroys field_144 and the tVisNotifiee part, and runs
	// tButton's. tTransporterGauge's (0x004c4a59) and tMultiStateSel's (0x004c9768) destructors
	// jump to it, and tCloakButton's (0x004ca6da) calls it.
	virtual ~tValueBtn();
	// 0x00686c60 (ret 4): the override of tControl's slot 37.
	virtual void vfunction37( tAsset *asset );
	// 0x004c1989: the override of tControl's slot 41.
	virtual void *vfunction41();
#ifdef fn_tValueBtn_cpp	// MATCH-ONLY: declared in every unit they change 0x0048eb9f
	// 0x00686ec0 (ret 4): the override of slot 21; wraps the state into 0 to field_140.
	virtual void vfunction21( int n );
	// 0x00686e50 (ret 4): the override of tNotifiee's slot 1.
	virtual void vfunction1( long param_1 );
#endif
	// 0x004c96c2: tControl's slot 42, then 0x00685fc0 on field_144.
	virtual void vfunction42();
	// 0x00686ef0 (ret 4), described above; the override of tControl's slot 43.
	virtual void vfunction43( tPoint pt );

	short field_140;	// the highest state: 0x00686ef0 wraps +0x70 to 0 past it
	tSpriteCntl field_144;	// built by 0x00684bb0
};

typedef char tValueBtn_size_is_0x17c[ sizeof( tValueBtn ) == 0x17c ? 1 : -1 ];

#endif	// tValueBtn_h
