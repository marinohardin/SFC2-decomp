//	tFlashShuttle.h: tFlashShuttle, a shuttle button that can flash.
// Evidence:  class (RTTI: tFlashShuttle is a tShuttleButton and a tFlasher; type descriptor
// 0x0084e3a8, vftables 0x007a6008, 0x007a5ffc for the part at +0x110 and 0x007a60d4 for the
// tFlasher at +0x190; original file unknown)

#ifndef tFlashShuttle_h
#define tFlashShuttle_h 1

#include "unsorted/tShuttleButton.h"
#include "unsorted/tFlasher.h"

// The constructor (0x004d6bec) runs tShuttleButton's (0x004d6c35), builds the tFlasher inline,
// sets bit 3 of +0x40 and stores the three vftables, as tFlashVarButton's does. The deleting
// destructor (0x004d6c76) calls 0x004d6c92. Object size 0x1a8 (tShuttleButton's 0x190, then the
// tFlasher).
class tFlashShuttle : public tShuttleButton, public tFlasher
{
public:
	tFlashShuttle();	// 0x004d6bec
	// HYPOTHESIS: 0x004d6c92, which the deleting destructor calls.
	virtual ~tFlashShuttle();
	// 0x004d6b70: tControl's slot 29 inline (field_74's 0x0067f400, then 0x0067d160), then
	// tFlasher::fn_004ca1e5 with the tSpriteCntl at +0x144 and the state at +0x70; shows the image
	// it picks (0x006849d0).
	virtual void vfunction30();
	// 0x004d6b3d: calls tFlasher's slot 1 on its part, then runs tShuttleButton's slot 42
	// (0x004d6cbb).
	virtual void vfunction43( tPoint pt );
};

typedef char tFlashShuttle_size_is_0x1a8[ sizeof( tFlashShuttle ) == 0x1a8 ? 1 : -1 ];

// 0x004d6bb7: makes a tFlashShuttle with new.
tFlashShuttle *fn_004d6bb7();

#endif	// tFlashShuttle_h
