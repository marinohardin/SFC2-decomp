//	tCloakButton.h: tCloakButton, the cloak button of the ship panel.
// Evidence:  class (RTTI: tCloakButton is a tValueBtn and a tFlasher; type descriptor 0x00854c20,
// vftables 0x007a4f0c, 0x007a4f00 for the part at +0x110 and 0x007a4f18 for the tFlasher;
// original file unknown)

#ifndef tCloakButton_h
#define tCloakButton_h 1

#include "unsorted/tValueBtn.h"
#include "unsorted/tPushToggle.h"	// fn_004cc845_Member
#include "unsorted/tFlasher.h"

class tAsset;

// The destructor (0x004ca6da) destroys field_198 (0x004cc845), stores tFlasher's vftable and runs
// tValueBtn's (0x004c18a1). Object size 0x1a0: tValueBtn's 0x17c, the tFlasher aligned to +0x180,
// and the 8-byte member at +0x198. HYPOTHESIS: the constructor is not identified.
class tCloakButton : public tValueBtn, public tFlasher
{
public:
	// No destructor is declared: the original's (0x004ca6da) stores no vtable of this class, as
	// only VC6's implicit one does. The deleting form is 0x004ca6be.
	// 0x004ca810 (ret 4): tObjBase's slot 7 (0x0067d040) with the area, then field_198 draws
	// (0x004cca05) with the surface at +0x14, the area, the rectangle at +0x34 and the state.
	virtual void vfunction8( const tRect *area );
	// 0x004ca839: tControl's slot 29 inline (field_74's 0x0067f400, then 0x0067d160); turns the
	// flashing on or off (tFlasher::vfunction2, 0x004ca293) when field_188 differs from the byte at
	// 0x009254f5, then tFlasher::fn_004ca1e5 with the tSpriteCntl at +0x144.
	virtual void vfunction30();
	// 0x004ca729 (ret 4): casts the asset (type descriptors 0x00853978 to 0x00853d60), runs
	// tValueBtn's slot 36 (0x00686c60) and sets field_198 up from it (0x004cc85e).
	virtual void vfunction37( tAsset *asset );
	// 0x004ca899 (ret 4): clears the byte at 0x009254f5, stops the flashing (tFlasher's slot 1
	// with 0) and, below state 2, tells the player's ship (0x008e1060) through its slots.
	virtual void vfunction43( tPoint pt );
	// 0x004ca6ac (ret 4, tFlasher's slot 1): stores the value in the byte at 0x009254f5, then runs
	// tFlasher's (0x004ca293).
	virtual void vfunction2( bool on );

	fn_004cc845_Member field_198;
};

typedef char tCloakButton_size_is_0x1a0[ sizeof( tCloakButton ) == 0x1a0 ? 1 : -1 ];

#endif	// tCloakButton_h
