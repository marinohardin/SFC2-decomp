//	tSFCPushBtn.h: tSFCPushBtn, the game's push button.
// Evidence:  class (RTTI: tSFCPushBtn is a tPushBtn; type descriptor 0x00854b80, vftables
// 0x007a4bb0 and 0x007a4ba4 for the part at +0x110; original file unknown)

#ifndef tSFCPushBtn_h
#define tSFCPushBtn_h 1

#include "unsorted/tPushToggle.h"	// tPushBtn, fn_004cc845_Member

class tAsset;

// The constructor (0x004c9f5a) runs tPushBtn's (0x004c7cf2), builds the member at +0x178
// (0x005298a6) and stores both vftables; the destructor (0x004ca006) destroys it (0x004cc845)
// and runs tPushBtn's (0x004c7e67). Object size 0x180: tSFCFireButton's (0x004caa8c) and
// tFlashButton's (0x004c9ef5) constructors start their members there.
class tSFCPushBtn : public tPushBtn
{
public:
	tSFCPushBtn();	// 0x004c9f5a
	// No destructor is declared: the original's (0x004ca006) stores no vtable, as only VC6's
	// implicit one does. The deleting form is 0x004c9fea.
	// 0x004cc7d1 (ret 4): tObjBase's slot 7 (0x0067d040) with the area, then field_178 draws
	// (0x004cca05) with the surface at +0x14, the area, the rectangle at +0x34 and the state
	// at +0x70.
	virtual void vfunction8( const tRect *area );
	// 0x004cc6ea (ret 4): casts the asset to its button asset (type descriptors 0x00853978 to
	// 0x00853fb8), runs tPushBtn's slot 36 (0x006863b0) and sets field_178 up from it
	// (0x004cc85e).
	virtual void vfunction37( tAsset *asset );

	fn_004cc845_Member field_178;
};

typedef char tSFCPushBtn_size_is_0x180[ sizeof( tSFCPushBtn ) == 0x180 ? 1 : -1 ];

#endif	// tSFCPushBtn_h
