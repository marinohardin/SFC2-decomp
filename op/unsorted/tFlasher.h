//	tFlasher.h: tFlasher, the mix-in that makes a control flash.
// Evidence:  class (RTTI: tFlasher has no base; type descriptor 0x00853a20, vftable 0x007a351c,
// 2 slots: the deleting destructor 0x004c451a and 0x004ca293; original file unknown)

#ifndef tFlasher_h
#define tFlasher_h 1

class tSpriteCntl;

// Object size 0x18. tFlashButton's constructor (0x004c9ef5) builds the part at its +0x180 inline:
// it clears +0x8 and +0xa, stores the vftable, sets +0x9 to 1 and +0x10 to 0.0. tSpeedGauge,
// tCloakButton, tFlashPToggle and tFlashVarButton hold the same part (RTTI).
class tFlasher
{
public:
	tFlasher()
	{
		field_9 = 1;
		field_8 = 0;
		field_a = 0;
		field_10 = 0.0;
	}
	// 0x004c4513 is an out-of-line copy; the derived destructors (0x004c9f9e) store the vftable
	// inline.
	virtual ~tFlasher();
	// 0x004ca293 (ret 4): turns the flashing on or off. Off while on: posts 0x8000 through the
	// object at 0x0096ed60 (0x0052c7cc). On: stores the time of 0x004c466a's object (its slot 6)
	// plus a constant in field_10; off: sets field_a.
	virtual void vfunction2( bool on );
	// 0x004ca1e5: HYPOTHESIS: picks the image to show while flashing. The slot-29 overrides of
	// tFlashButton (0x004ca19e), tFlashVarButton (0x004ca0f1) and tFlashPToggle (0x004c92bf) pass
	// their tSpriteCntl, a local word for the image, their state (tControl +0x70) and 1, and when
	// it returns true show that image (0x006849d0).
	bool fn_004ca1e5( tSpriteCntl *sprites, int *image, int state, bool flag );

	// The double aligns the class to 8, so the members start at +0x8, past the vftable pointer.
	bool field_8;	// the flashing is on (0x004ca293 compares and stores it)
	unsigned char field_9;	// HYPOTHESIS: a flag; the constructor sets it to 1
	unsigned char field_a;	// HYPOTHESIS: a flag; 0x004ca293 sets it when the flashing stops
	double field_10;	// HYPOTHESIS: the time the flashing started; the constructor clears it
};

// MATCH-ONLY: the body is empty in the original: the deleting destructor built from it is exact.
// FUNCTION: STARFLEETOP 0x004c451a
// FUNCTION: STARFLEETOP 0x004c4513
inline tFlasher::~tFlasher()
{
}

typedef char tFlasher_size_is_0x18[ sizeof( tFlasher ) == 0x18 ? 1 : -1 ];

#endif	// tFlasher_h
