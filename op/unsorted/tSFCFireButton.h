//	tSFCFireButton.h: tSFCFireButton, the fire button of the weapon panels.
// Evidence:  class (RTTI: tSFCFireButton is a tSFCPushBtn; type descriptor 0x00854c68, vftables
// 0x007a5088 and 0x007a507c for the part at +0x110; original file unknown)

#ifndef tSFCFireButton_h
#define tSFCFireButton_h 1

#include "unsorted/tSFCPushBtn.h"

// The constructor (0x004caa8c) runs tSFCPushBtn's (0x004c9f5a), sets bit 3 of +0x40, clears
// +0x181 and +0x190, stores both vftables, sets +0x180 to 1 and +0x188 to 0.0. The destructor
// (0x004cab19) stores both vftables, destroys +0x178 (0x004cc845) and runs tPushBtn's
// (0x004c7e67). Object size 0x198: the double at +0x188 aligns it to 8.
// Slots 48 to 50 are the ones tSFCFireButton adds: 0x004caa09 calls slot 50 at +0xc4.
class tSFCFireButton : public tSFCPushBtn
{
public:
	tSFCFireButton();	// 0x004caa8c
	virtual ~tSFCFireButton();	// 0x004cab19; the deleting form is 0x004caafd
	// 0x004caa09: tControl's slot 29 inline (field_74's 0x0067f400, then 0x0067d160); when the
	// state at +0x70 disagrees with slot 50, flips it and shows the image of the new state
	// (0x006849d0 with the entry of the array at +0x14c).
	virtual void vfunction30();
	// 0x004ca9e3 (ret 4): runs tPushBtnBase's slot 42 (0x00686640) with the point.
	virtual void vfunction43( tPoint pt );
	virtual void vfunction48( bool value );	// 0x004caac9: stores field_190
	virtual void vfunction49( bool value );	// 0x004caad6: stores value != 0 in field_181
	// 0x004caae7: field_190 while field_181 is set, else the byte at 0x009254f6.
	virtual bool vfunction50();

	unsigned char field_180;	// HYPOTHESIS: a flag; the constructor sets it to 1
	bool field_181;	// field_190 is used while it is set (0x004caae7)
	double field_188;	// HYPOTHESIS: a time; the constructor clears it
	bool field_190;	// the value 0x004caae7 returns while field_181 is set
};

typedef char tSFCFireButton_size_is_0x198[ sizeof( tSFCFireButton ) == 0x198 ? 1 : -1 ];

#endif	// tSFCFireButton_h
