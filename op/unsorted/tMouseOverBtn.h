//	tMouseOverBtn.h: tMouseOverBtn, a push button that reports the mouse passing over it.
// Evidence:  class (RTTI: tMouseOverBtn is a tPushBtn; type descriptor 0x00854ab8, vftables
// 0x007a47f0 and 0x007a47e4 for the part at +0x110; original file unknown)

#ifndef tMouseOverBtn_h
#define tMouseOverBtn_h 1

#include "unsorted/tPushToggle.h"	// tPushBtn

// The destructor (0x004c9ced) stores both vftables and jumps to tPushBtn's (0x004c7e67).
// HYPOTHESIS: no members of its own (object size 0x178, tPushBtn's); the constructor is inline
// in the factory.
class tMouseOverBtn : public tPushBtn
{
public:
	tMouseOverBtn() {}
	virtual ~tMouseOverBtn();	// 0x004c9ced; the deleting form is 0x004c9cd1
	// 0x004c9bf9: the event handler; tests the flags at +0x40 and +0xe0 and ends in tControl's
	// (0x00685c80).
	virtual bool vfunction31( c_tListBox_Base_Event *event );
	// 0x004c9bb6: tPushBtnBase's slot 46 (0x00686750), then, unless the notifier at +0x114 casts
	// to the type descriptor 0x00854a98, tells it (its slot 1 with the part at +0x110 and 2).
	virtual void vfunction47();
};

typedef char tMouseOverBtn_size_is_0x178[ sizeof( tMouseOverBtn ) == 0x178 ? 1 : -1 ];

#endif	// tMouseOverBtn_h
