//	tFlashButton.h: tFlashButton, a push button that can flash.
// Evidence:  class (RTTI: tFlashButton is a tSFCPushBtn and a tFlasher; type descriptor
// 0x00854ba0, vftables 0x007a4ad8, 0x007a4acc for the part at +0x110 and 0x007a4b98 for the
// tFlasher at +0x180; original file unknown)

#ifndef tFlashButton_h
#define tFlashButton_h 1

#include "unsorted/tSFCPushBtn.h"
#include "unsorted/tFlasher.h"

// The constructor (0x004c9ef5) runs tSFCPushBtn's (0x004c9f5a), builds the tFlasher inline, sets
// bit 3 of +0x40 and stores the three vftables. The destructor (0x004c9f9e) stores tFlasher's
// vftable, destroys +0x178 (0x004cc845) and runs tPushBtn's (0x004c7e67). Object size 0x198
// (tSFCPushBtn's 0x180 and the 0x18-byte tFlasher).
class tFlashButton : public tSFCPushBtn, public tFlasher
{
public:
	tFlashButton();	// 0x004c9ef5
	// No destructor is declared: the original's (0x004c9f9e) stores no vtable of this class, as
	// only VC6's implicit one does. The deleting form is 0x004c9f3e.
	// 0x004ca19e: tControl's slot 29 inline (field_74's 0x0067f400, then 0x0067d160), then
	// tFlasher::fn_004ca1e5 with the tSpriteCntl at +0x140; shows the image it picks
	// (0x006849d0).
	virtual void vfunction30();
	// 0x004ca16b (ret 4): stops the flashing (tFlasher's slot 1 with 0), then runs
	// tPushBtnBase's slot 42 (0x00686640) with the point.
	virtual void vfunction43( tPoint pt );
};

typedef char tFlashButton_size_is_0x198[ sizeof( tFlashButton ) == 0x198 ? 1 : -1 ];

#endif	// tFlashButton_h
