//	tMusicVolBar.h: tMusicVolBar, the bar that sets the music volume.
// Evidence:  class (RTTI: tMusicVolBar is a tDragBar; type descriptor 0x00853cf8, vftables
// 0x007a2b5c and 0x007a2b50 for the tVisNotifiee part at +0xe4; original file unknown)

#ifndef tMusicVolBar_h
#define tMusicVolBar_h 1

#include "unsorted/tDragBar.h"

// The constructor (0x004c1261) runs tDragBar's (0x004c07d8) and sets the bar's range and value
// from constants and globals; the destructor (0x004c12f1) calls 0x00671520 on a global value and
// unbinds a name before tDragBar's (0x004c09c8). No member of its own is used: object size 0x124,
// tDragBar's, as tSoundVolBar.
class tMusicVolBar : public tDragBar
{
public:
	tMusicVolBar();	// 0x004c1261
	virtual ~tMusicVolBar();	// 0x004c12f1; the deleting form is 0x004c12d5
	virtual void vfunction55( float value );	// 0x004c05a2: runs tDragBar's (0x004bfb4f) first
};

typedef char tMusicVolBar_size_is_0x124[ sizeof( tMusicVolBar ) == 0x124 ? 1 : -1 ];

#endif	// tMusicVolBar_h
