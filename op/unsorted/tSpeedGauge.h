//	tSpeedGauge.h: tSpeedGauge, the speed gauge of the ship panel.
// Evidence:  class (RTTI: tSpeedGauge is a tGauge and a tFlasher; type descriptor 0x00853fd8,
// vftables 0x007a3470, 0x007a3464 for the tVisNotifiee part at +0x64 and 0x007a3458 for the
// tFlasher at +0xb0; original file unknown)

#ifndef tSpeedGauge_h
#define tSpeedGauge_h 1

#include "unsorted/tGauge.h"
#include "unsorted/tFlasher.h"
#include "unsorted/tValueBase.h"	// tValue

// The constructor (0x004c447f) runs tGauge's (0x004c3e89), builds the tFlasher inline and the
// tValue<float> at +0xc8 (tValueBase's 0x00436633, then its vftable 0x0079bc18), sets bit 3 of
// +0x40, stores the three vftables and binds field_c8 to the name at 0x00853ff4 (0x004d35ac). The
// destructor (0x004c4553) unbinds it (0x004d35bf), destroys it inline (0x00799570, then
// tNotifier's 0x006711c0), stores tFlasher's vftable and runs tGauge's (0x004c3f8e). Object size
// 0xe8: tGauge's 0xac, the tFlasher aligned to +0xb0, the 0x1c-byte value, aligned to 8.
class tSpeedGauge : public tGauge, public tFlasher
{
public:
	tSpeedGauge();	// 0x004c447f
	virtual ~tSpeedGauge();	// 0x004c4553; the deleting form is 0x004c4537
	// 0x004c46df (ret 4): while the flasher's field_9 is clear, tGauge's slot 7 (0x004c423c);
	// else draws the frame at +0x4c itself (0x0067d280).
	virtual void vfunction8( const tRect *area );
	// 0x004c4608: the flashing step: compares the time of 0x004c466a's object with field_c0 and
	// flips field_b9 (0x0045f4c2 redraws).
	virtual void vfunction30();
	// 0x004c45e5: tGauge's slot 41 (0x004c4088), then gives field_94 to field_c8 (its slot 1).
	virtual void vfunction42();
	// 0x004c45d3 (ret 4, tFlasher's slot 1): stores the value in the byte at 0x009251a4, then
	// runs tFlasher's (0x004ca293).
	virtual void vfunction2( bool on );

	tValue< float > field_c8;	// bound to the name at 0x00853ff4
};

typedef char tSpeedGauge_size_is_0xe8[ sizeof( tSpeedGauge ) == 0xe8 ? 1 : -1 ];

#endif	// tSpeedGauge_h
