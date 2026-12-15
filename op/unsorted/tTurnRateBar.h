//	tTurnRateBar.h: tTurnRateBar, the bar that sets the ship's turn rate.
// Evidence:  class (RTTI: tTurnRateBar is a tDragBar; type descriptor 0x00853c80, vftables
// 0x007a2880 and 0x007a2874 for the tVisNotifiee part at +0xe4; original file unknown)

#ifndef tTurnRateBar_h
#define tTurnRateBar_h 1

#include "unsorted/tDragBar.h"
#include "unsorted/tValueBase.h"	// tMinMaxFloat, tValue

// The constructor (0x004c0df1) runs tDragBar's (0x004c07d8), builds the tValue<float> at +0x124
// (tValueBase's 0x00436633, then its vftable 0x0079bc18) and the tMinMaxFloat at +0x140
// (0x00436612), binds field_140 to the name at 0x008438ec and field_124 to the one at 0x00853c9c
// (0x004d35ac), sets field_140's range through its slots 5 and 2 and gives its value (+0x158)
// to field_124. The destructor is 0x004c0ed3. Object size 0x164.
class tTurnRateBar : public tDragBar
{
public:
	tTurnRateBar();	// 0x004c0df1
	virtual ~tTurnRateBar();	// 0x004c0ed3; the deleting form is 0x004c0eb7
	// 0x004c0409: tDragBar's slot 48 (0x004bf971), then gives the value to field_124 (its
	// slot 1).
	virtual void vfunction49();
	virtual void vfunction55( float value );	// 0x004c042c

	tValue< float > field_124;	// bound to the name at 0x00853c9c
	tMinMaxFloat field_140;	// bound to the name at 0x008438ec
};

typedef char tTurnRateBar_size_is_0x164[ sizeof( tTurnRateBar ) == 0x164 ? 1 : -1 ];

#endif	// tTurnRateBar_h
