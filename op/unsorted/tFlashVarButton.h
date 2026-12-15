//	tFlashVarButton.h: tFlashVarButton, an image button that can flash.
// Evidence:  class (RTTI: tFlashVarButton is a tVariableBtn and a tFlasher; type descriptor
// 0x00854bc0, vftables 0x007a4c7c, 0x007a4c70 for the part at +0x110 and 0x007a4d5c for the
// tFlasher at +0x1a0; original file unknown)

#ifndef tFlashVarButton_h
#define tFlashVarButton_h 1

#include "unsorted/tVarImageBtn.h"	// tVariableBtn
#include "unsorted/tFlasher.h"

// The constructor (0x004ca073) runs tVariableBtn's (0x004d5000), builds the tFlasher inline, sets
// bit 3 of +0x40 and stores the three vftables. The implicit destructor (0x004ca0d8) stores tFlasher's
// vftable and jumps to tVarImageBtn's (0x004d6dfd). Object size 0x1b8 (tVariableBtn's 0x19c,
// the tFlasher aligned to +0x1a0).
class tFlashVarButton : public tVariableBtn, public tFlasher
{
public:
	tFlashVarButton();	// 0x004ca073
	// MATCH-ONLY: the original declares no destructor (the implicit one, 0x004ca0d8, stores only
	// tFlasher's vftable); this declared one stands in so the deleting form (0x004ca0bc) has a
	// definition to sit on.
	virtual ~tFlashVarButton();
	// 0x004ca0f1: tControl's slot 29 inline (field_74's 0x0067f400, then 0x0067d160), then
	// tFlasher::fn_004ca1e5 with the tSpriteCntl at +0x144; shows the image it picks
	// (0x006849d0).
	virtual void vfunction30();
	// 0x004ca138 (ret 4): stops the flashing (tFlasher's slot 1 with 0), then runs
	// tVariableBtn's slot 42 (0x004d5282) with the point.
	virtual void vfunction43( tPoint pt );
};

typedef char tFlashVarButton_size_is_0x1b8[ sizeof( tFlashVarButton ) == 0x1b8 ? 1 : -1 ];

#endif	// tFlashVarButton_h
