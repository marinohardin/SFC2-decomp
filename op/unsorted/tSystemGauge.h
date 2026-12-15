//	tSystemGauge.h: tSystemGauge, a ship system's gauge.
// Evidence:  class (RTTI: tSystemGauge is a tGauge; type descriptor 0x00854040, vftables
// 0x007a35ec and 0x007a35e0 for the tVisNotifiee part at +0x64; original file unknown)

#ifndef tSystemGauge_h
#define tSystemGauge_h 1

#include "unsorted/tGauge.h"
#include "unsorted/tValueBase.h"	// tValue

// The constructor (0x004c48bb) runs tGauge's (0x004c3e89), builds the tValue<float> at +0xac
// (tValueBase's 0x00436633, then its vftable 0x0079bc18), stores both vftables and binds field_ac
// to the name at 0x0085405c (0x004d35ac). Object size 0xc8 (tGauge's 0xac and the 0x1c-byte
// value), as tPowerGauge.
class tSystemGauge : public tGauge
{
public:
	tSystemGauge();	// 0x004c48bb
	virtual ~tSystemGauge();	// 0x004c4933; the deleting form is 0x004c4917
	// 0x004c4997: HYPOTHESIS: as tPowerGauge's 0x004c4838 (the same size and shape).
	virtual void vfunction42();

	tValue< float > field_ac;	// bound to the name at 0x0085405c
};

typedef char tSystemGauge_size_is_0xc8[ sizeof( tSystemGauge ) == 0xc8 ? 1 : -1 ];

#endif	// tSystemGauge_h
