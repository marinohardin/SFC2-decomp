//	tControl.h: tControl, the base of the controls (buttons, bars, lists).
// Evidence:  class (RTTI: tControl is a tVisStateObject, tVisObject, tObjBase; vftable 0x007a24d8,
// 47 slots; constructor 0x00684a70, destructor 0x004c0861, deleting destructor 0x004c096f;
// original file unknown). Object size 0xe4: tDragBar's constructor (0x004c07d8) builds its
// tVisNotifiee part at +0xe4.

#ifndef tControl_h
#define tControl_h 1

#include "unsorted/tVisStateObject.h"
#include "unsorted/tVisGroup.h"	// tMachine

class tAsset;

// Slot n of the vftable is vfunction(n+1); slots 1 to 36 are tObjBase's. tControl overrides 11
// to 13 (0x004c0942, 0x004c0928, 0x004c0935), 18 (0x00686080), 20 and 21 (0x004c08f9,
// 0x004c08fd), 30 (0x004c095a), 31 (0x00685c80) and 35 (0x006860b0); only the slots whose
// bodies need it, or that a derived class calls by name, are declared again here.
class tControl : public tVisStateObject
{
public:
	tControl();	// 0x00684a70
	// 0x004c0861: calls 0x00686060, then the members' destructors (tMachine 0x0067f490).
	virtual ~tControl();
	virtual bool vfunction11();	// 0x004c0942
	virtual void vfunction12();	// 0x004c0928
	virtual void vfunction13();	// 0x004c0935
	virtual int vfunction20();	// 0x004c08f9
	virtual void vfunction21( int n );	// 0x004c08fd
	virtual void vfunction18();	// 0x00686080
	// 0x004c095a: hands the control to field_74 (0x0067f400), then runs tObjBase's slot 29
	// (0x0067d160).
	virtual void vfunction30();
	// 0x00685c80: the event handler; tDropList's (0x004c1aa4) and tMetaMapControl's
	// (0x005e4470) end by calling it directly.
	virtual bool vfunction31( c_tListBox_Base_Event *event );
	// 0x006860b0: drops the mouse-over object when another target is given, then tObjBase's.
#ifdef TCONTROL_SLOT35	// MATCH-ONLY: declared in every unit it changes 0x0048eb9f
	virtual void vfunction35( c_tObjBase_Field10 *target );
#endif
	// 0x00685c40 (ret 4): HYPOTHESIS: loads the control from its asset, as tVisObject's slot 37.
	virtual void vfunction37( tAsset *asset );
	// 0x004c0907: hands the control and both values to field_74 (0x0067f090); slots 12 and 13
	// call it with 0xb and 0xc, slot 40 with 0 and 0.
	virtual void vfunction38( int param_2, int param_3 );
	virtual void vfunction39();	// 0x00685f80
	virtual void vfunction40();	// 0x004c091b
	virtual void *vfunction41();	// 0x00402fa5, shared; HYPOTHESIS: the type pointed to is not known
	virtual void vfunction42();	// 0x00685bd0, named tVisStateObject's by the analysis
	virtual void vfunction43( tPoint pt );	// 0x00401038, an empty function with one argument
	virtual void vfunction44( tPoint pt );	// 0x00685ee0
	virtual void vfunction45( tPoint pt );	// 0x00685f10
	// MATCH-ONLY: the slot takes a point (0x00685c80 and tTextEdit's 0x00697da0), but declaring that
	// everywhere changes the code VC6 generates for 0x0048eb9f, 0x0048e7be and 0x004caa09.
#if defined( TVISSTATEOBJECT_STATE_MEMBERS ) || defined( TCONTROL_SLOT46_TAKES_POINT )
	virtual void vfunction46( tPoint pt );	// 0x00401038
#else
	virtual void vfunction46();	// 0x00401038
#endif
	virtual void vfunction47();	// 0x00685f40

	// The bodies of slots 44, 45, 47 and 39, called directly by tPushBtnBase (0x006866f0,
	// 0x00686720, 0x00686750, 0x00686770) under these names.
	void fn_00685ee0( tPoint pt );
	void fn_00685f10( tPoint pt );
	void fn_00685f40();
	void fn_00685f80();
	void fn_00686060();	// HYPOTHESIS: a member of tControl; the destructor calls it first

	int field_70;	// slot 20 (0x004c08f9) returns it, slot 21 (0x004c08fd) sets it; tPushBtnBase sets 1 while pressed
	// The control's state machine (tVisGroup.h): slot 30 (0x004c095a) calls 0x0067f400 on it, slot 38
	// 0x0067f090, the destructor 0x0067f490.
	tMachine field_74;
	int field_e0;	// HYPOTHESIS: flags; tPushBtnBase::vfunction47 (0x00686750) tests bit 1
};

// MATCH-ONLY: the original expands the destructor (0x004c0861) in tTextEdit's (0x00698480); a unit
// that expands it defines TCONTROL_INLINE_DESTRUCTOR.
#ifdef TCONTROL_INLINE_DESTRUCTOR
inline tControl::~tControl()
{
	fn_00686060();
}
#endif

typedef char tControl_size_is_0xe4[ sizeof( tControl ) == 0xe4 ? 1 : -1 ];

#endif	// tControl_h
