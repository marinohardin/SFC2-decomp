//	tScrollSpeedBar.h: tScrollSpeedBar, the bar that sets the scroll speed.
// Evidence:  class (RTTI: tScrollSpeedBar is a tDragBar; type descriptor 0x00853d38, vftables
// 0x007a2d44 and 0x007a2d38 for the tVisNotifiee part at +0xe4; original file unknown)

#ifndef tScrollSpeedBar_h
#define tScrollSpeedBar_h 1

#include "unsorted/tDragBar.h"

// The constructor (0x004c1479) runs tDragBar's (0x004c07d8) and sets the bar's range and value
// from constants and globals; the destructor (0x004c14fd) calls 0x00671520 on a global value and
// unbinds a name before tDragBar's (0x004c09c8). No member of its own is used: object size 0x124,
// tDragBar's, as tSoundVolBar.
class tScrollSpeedBar : public tDragBar
{
public:
	tScrollSpeedBar();	// 0x004c1479
	virtual ~tScrollSpeedBar();	// 0x004c14fd; the deleting form is 0x004c14e1
	virtual void vfunction55( float value );	// 0x004c075a: runs tDragBar's (0x004bfb4f) first
};

typedef char tScrollSpeedBar_size_is_0x124[ sizeof( tScrollSpeedBar ) == 0x124 ? 1 : -1 ];

#endif	// tScrollSpeedBar_h
