//	tVoiceVolBar.h: tVoiceVolBar, the bar that sets the voice volume.
// Evidence:  class (RTTI: tVoiceVolBar is a tDragBar; type descriptor 0x00853d18, vftables
// 0x007a2c50 and 0x007a2c44 for the tVisNotifiee part at +0xe4; original file unknown)

#ifndef tVoiceVolBar_h
#define tVoiceVolBar_h 1

#include "unsorted/tDragBar.h"

// The constructor (0x004c136d) runs tDragBar's (0x004c07d8) and sets the bar's range and value
// from constants and globals; the destructor (0x004c13fd) calls 0x00671520 on a global value and
// unbinds a name before tDragBar's (0x004c09c8). No member of its own is used: object size 0x124,
// tDragBar's, as tSoundVolBar.
class tVoiceVolBar : public tDragBar
{
public:
	tVoiceVolBar();	// 0x004c136d
	virtual ~tVoiceVolBar();	// 0x004c13fd; the deleting form is 0x004c13e1
	virtual void vfunction55( float value );	// 0x004c06f4: runs tDragBar's (0x004bfb4f) first
};

typedef char tVoiceVolBar_size_is_0x124[ sizeof( tVoiceVolBar ) == 0x124 ? 1 : -1 ];

#endif	// tVoiceVolBar_h
