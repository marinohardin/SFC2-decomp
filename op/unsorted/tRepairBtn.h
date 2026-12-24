//	tRepairBtn.h: tRepairBtn, the repair button of the ship panel.
// Evidence:  class (RTTI: tRepairBtn is a tSystemButton; type descriptor 0x0084cb90, vftables
// 0x007a5e40 and 0x007a5e34 for the part at +0x110; original file unknown)

#ifndef tRepairBtn_h
#define tRepairBtn_h 1

#include "unsorted/tVarImageBtn.h"	// tSystemButton

// HYPOTHESIS: no members of its own: tHitNRunBtn's constructor (0x004d6a84) runs tSystemButton's
// (0x004d503e) directly, so tRepairBtn's is inline; its store of field_184 is seen in the factory
// 0x004d6978 (tHitNRunBtn's own store replaces it). vfunction48's argument is taken as int.
class tRepairBtn : public tSystemButton
{
public:
	tRepairBtn() { field_184 = 3; }	// stored after the vftables
	// 0x004d69e1 (slot 47): calls tVarImageBtn's slot 47 (0x004d4de4) with the argument.
	virtual void vfunction48( int arg );
	// 0x004d69ed: the override of tControl's slot 42.
	virtual void vfunction43( tPoint pt );
};

typedef char tRepairBtn_size_is_0x188[ sizeof( tRepairBtn ) == 0x188 ? 1 : -1 ];

#endif	// tRepairBtn_h
