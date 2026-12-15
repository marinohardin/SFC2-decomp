//	tAmbientLightBar.h: tAmbientLightBar, the bar that sets the ambient light.
// Evidence:  class (RTTI: tAmbientLightBar is a tDragBar; type descriptor 0x00853bf0, vftables
// 0x007a25a4 and 0x007a2598 for the tVisNotifiee part at +0xe4; original file unknown)

#ifndef tAmbientLightBar_h
#define tAmbientLightBar_h 1

#include "unsorted/tDragBar.h"
#include "unsorted/tValueBase.h"	// tMinMaxFloat, tValue

// The constructor (0x004c0a47) runs tDragBar's (0x004c07d8), builds the tMinMaxFloat at +0x124
// (0x00436612) and the tValue<float> at +0x148 (tValueBase's 0x00436633, then its vftable
// 0x0079bc18), binds field_124 to the name at 0x00853c2c and field_148 to the one at 0x00853c10
// (0x004d35ac), sets field_124's range through its slots 5 and 2 and gives its value (+0x13c) to
// field_148. The destructor (0x004c0b1f) calls field_124's 0x00671520, unbinds both names
// (0x004d35bf), destroys both members inline and runs tDragBar's (0x004c09c8). Object size 0x164.
class tAmbientLightBar : public tDragBar
{
public:
	tAmbientLightBar();	// 0x004c0a47
	virtual ~tAmbientLightBar();	// 0x004c0b1f; the deleting form is 0x004c0b03
	// 0x004c0689 (ret 4): tDragBar's slot 54 (0x004bfb4f) with the value, stores it in the float
	// at 0x0083e7ac and gives it to field_148 (its slot 1).
	virtual void vfunction55( float value );

	tMinMaxFloat field_124;	// bound to the name at 0x00853c2c
	tValue< float > field_148;	// bound to the name at 0x00853c10
};

typedef char tAmbientLightBar_size_is_0x164[ sizeof( tAmbientLightBar ) == 0x164 ? 1 : -1 ];

#endif	// tAmbientLightBar_h
