//	tChargeRateBar.h: tChargeRateBar, the bar that sets a weapon's charge rate.
// Evidence:  class (RTTI: tChargeRateBar is a tDragBar; type descriptor 0x00853ca8, vftables
// 0x007a2974 and 0x007a2968 for the tVisNotifiee part at +0xe4; original file unknown)

#ifndef tChargeRateBar_h
#define tChargeRateBar_h 1

#include "unsorted/tDragBar.h"
#include "unsorted/tValueBase.h"	// tMinMaxFloat, tValue

// The constructor (0x004c0fa3) runs tDragBar's (0x004c07d8), builds the tMinMaxFloat at +0x124
// (0x00436612) and the tValue<float> at +0x148 (tValueBase's 0x00436633, then its vftable
// 0x0079bc18), binds field_124 to the name at 0x008438fc and field_148 to the one at 0x00853cc8
// (0x004d35ac), sets field_124's range through its slots 5 and 2 and gives its value to
// field_148. The destructor is 0x004c1085. Object size 0x164. tTurnRateBar (tTurnRateBar.h) holds
// the same two members the other way round.
class tChargeRateBar : public tDragBar
{
public:
	tChargeRateBar();	// 0x004c0fa3
	virtual ~tChargeRateBar();	// 0x004c1085; the deleting form is 0x004c1069
	// 0x004c04b8: tDragBar's slot 48 (0x004bf971), then gives the value to field_148 (its
	// slot 1).
	virtual void vfunction49();
	virtual void vfunction55( float value );	// 0x004c04db

	tMinMaxFloat field_124;	// bound to the name at 0x008438fc
	tValue< float > field_148;	// bound to the name at 0x00853cc8
};

typedef char tChargeRateBar_size_is_0x164[ sizeof( tChargeRateBar ) == 0x164 ? 1 : -1 ];

#endif	// tChargeRateBar_h
