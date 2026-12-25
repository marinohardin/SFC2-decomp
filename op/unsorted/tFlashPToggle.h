//	tFlashPToggle.h: tFlashPToggle, a toggle button that can flash.
// Evidence:  class (RTTI: tFlashPToggle is a tPushToggle and a tFlasher; type descriptor
// 0x008549e8, vftables 0x007a4150, 0x007a4144 for the part at +0x110 and 0x007a4210 for the
// tFlasher at +0x188; original file unknown)

#ifndef tFlashPToggle_h
#define tFlashPToggle_h 1

#include "unsorted/tPushToggle.h"
#include "unsorted/tFlasher.h"

// The constructor (0x004c920e) runs tPushToggle's (0x004c8f4e), builds the tFlasher inline, sets
// bit 3 of +0x40 and stores the three vftables. The destructor (0x004c9273) stores tFlasher's
// vftable and jumps to tPushToggle's (0x004c8fcd). Object size 0x1a0 (tPushToggle's 0x184,
// the tFlasher aligned to +0x188).
class tFlashPToggle : public tPushToggle, public tFlasher
{
public:
	tFlashPToggle();	// 0x004c920e
	// No destructor is declared: the original's (0x004c9273) stores only tFlasher's vftable, as
	// VC6's implicit one does. The deleting form is 0x004c9257.
	// 0x004c92bf: tControl's slot 29 inline (field_74's 0x0067f400, then 0x0067d160), then
	// tFlasher::fn_004ca1e5 with the tSpriteCntl at +0x144; shows the image it picks
	// (0x006849d0).
	virtual void vfunction30();
	// 0x004c928c (ret 4): stops the flashing (tFlasher's slot 1 with 0), then runs
	// tPushToggle's slot 42 (0x004c9095) with the point.
	virtual void vfunction43( tPoint pt );
};

typedef char tFlashPToggle_size_is_0x1a0[ sizeof( tFlashPToggle ) == 0x1a0 ? 1 : -1 ];

#endif	// tFlashPToggle_h
