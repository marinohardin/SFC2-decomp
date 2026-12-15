//	tSoundVolBar.h: tSoundVolBar, the bar that sets the sound effects volume.
// Evidence:  class (RTTI: tSoundVolBar is a tDragBar; type descriptor 0x00853cd8, vftables
// 0x007a2a68 and 0x007a2a5c for the tVisNotifiee part at +0xe4; original file unknown)

#ifndef tSoundVolBar_h
#define tSoundVolBar_h 1

#include "unsorted/tDragBar.h"

// The constructor (0x004c1155) runs tDragBar's (0x004c07d8) and sets the bar's range and value
// from constants and globals; the destructor (0x004c11e5) calls 0x00671520 on a global value and
// unbinds a name before tDragBar's (0x004c09c8). No member of its own is used: object size 0x124,
// tDragBar's. tMusicVolBar, tVoiceVolBar and tScrollSpeedBar have the same shape.
class tSoundVolBar : public tDragBar
{
public:
	tSoundVolBar();	// 0x004c1155
	virtual ~tSoundVolBar();	// 0x004c11e5; the deleting form is 0x004c11c9
	virtual void vfunction55( float value );	// 0x004c0633: runs tDragBar's (0x004bfb4f) first
};

typedef char tSoundVolBar_size_is_0x124[ sizeof( tSoundVolBar ) == 0x124 ? 1 : -1 ];

#endif	// tSoundVolBar_h
