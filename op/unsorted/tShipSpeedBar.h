//	tShipSpeedBar.h: tShipSpeedBar, the bar that sets the ship's speed.
// Evidence:  class (RTTI: tShipSpeedBar is a tDragBar; type descriptor 0x00853c40, vftables
// 0x007a2698 and 0x007a268c for the tVisNotifiee part at +0xe4; original file unknown)

#ifndef tShipSpeedBar_h
#define tShipSpeedBar_h 1

#include "unsorted/tDragBar.h"

// The destructor (0x004c0c15) stores both vftables and jumps to tDragBar's (0x004c09c8).
// HYPOTHESIS: no members of its own (object size 0x124, tDragBar's); the constructor is not
// identified.
class tShipSpeedBar : public tDragBar
{
public:
	virtual ~tShipSpeedBar();	// 0x004c0c15; the deleting form is 0x004c0bf9
	virtual void vfunction51( float value );	// 0x004c010b
	virtual void vfunction55( float value );	// 0x004c019f
};

typedef char tShipSpeedBar_size_is_0x124[ sizeof( tShipSpeedBar ) == 0x124 ? 1 : -1 ];

#endif	// tShipSpeedBar_h
