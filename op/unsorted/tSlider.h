//	tSlider.h: tSlider, the slider control.
// Evidence:  class (RTTI: tSlider type descriptor 0x008547d0; vftable 0x007b84a0, 56 slots, and a
// second one, 0x007b8584, for the tVisNotifiee at +0xe4). Object size 0x124 (the allocation at
// 0x00685718); constructor 0x00687ba0.

#ifndef tSlider_h
#define tSlider_h 1

#include "unsorted/tControl.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee

class tSliderThumb;

// tSlider is a tControl (0xe4 bytes) and a tVisNotifiee (0x30 bytes at +0xe4: vftable 0x007b8584,
// 0x007a1eec and 0x007a0ecc before the constructor ends, the word at +0xe8 cleared, a tString
// constructed at +0xec by 0x006230d0). Slots 1 to 47 are tControl's (tControl.h); the slot n of
// the vftable is vfunction(n+1), and tSlider adds slots 48 to 56.
class tSlider : public tControl, public tVisNotifiee
{
public:
	tSlider();
	virtual ~tSlider();	// slot 3; the deleting form is 0x0068a270, the body 0x0068a290
	// MATCH-ONLY: the deleting destructor, written out in its unit.
	tSlider *scalar_deleting_destructor( unsigned char flags );
	virtual void vfunction1( long code );	// tNotifiee's slot 0
	virtual int vfunction20();	// 0x0068a260
	virtual void vfunction37( tAsset *asset );	// 0x0068a250
	virtual void vfunction21( int n );
	virtual void vfunction48();
	virtual void vfunction49();
	virtual void vfunction50();
	virtual void vfunction51( int value );
	virtual void vfunction52();
	virtual void vfunction53();
	virtual void vfunction54();
	virtual void vfunction55( int value );
	virtual void vfunction56( int value );

	// HYPOTHESIS: overrides, at the addresses of the analysis: vfunction20 0x0068a260,
	// vfunction21 0x00687fc0, vfunction37 0x0068a250, vfunction48 0x00688160, vfunction49
	// 0x00687ea0, vfunction50 0x006880c0, vfunction51 0x00687f80, vfunction53 and vfunction54
	// 0x0068a240, vfunction55 0x00688070, vfunction56 0x00688020.

	// HYPOTHESIS: the slots of the tVisNotifiee at +0xe4 (vftable 0x007b8584; this points at +0xe4
	// when they run): slot 0 is 0x006881c0, slot 1 is 0x0068a330.
	void fn_0068a330();
	// HYPOTHESIS: unclassed in the symbol table; it lies between tSlider's constructor and its
	// slot functions. It loads the slider from its asset, with the thumb given or a new one.
	void fn_00687c30( tAsset *asset, tSliderThumb *param_2 );

	int field_114;	// 0 in the constructor
	int field_118;	// 0 in the constructor
	int field_11C;	// 0 in the constructor
	unsigned char field_120;	// HYPOTHESIS: selects the horizontal axis when nonzero.
};

typedef char tSlider_size_is_0x124[ sizeof( tSlider ) == 0x124 ? 1 : -1 ];

#endif	// tSlider_h
