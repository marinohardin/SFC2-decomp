//	tPowerGauge.h: tPowerGauge, the power gauge of the ship panel.
// Evidence:  class (RTTI: tPowerGauge is a tGauge; type descriptor 0x00854008, vftables
// 0x007a3534 and 0x007a3528 for the tVisNotifiee part at +0x64; original file unknown)

#ifndef tPowerGauge_h
#define tPowerGauge_h 1

#include "unsorted/tGauge.h"
#include "unsorted/tValueBase.h"	// tValue

// The constructor (0x004c475c) runs tGauge's (0x004c3e89), builds the tValue<float> at +0xac
// (tValueBase's 0x00436633, then its vftable 0x0079bc18), stores both vftables and binds field_ac
// to the name at 0x0084f5ec (0x004d35ac). Object size 0xc8 (tGauge's 0xac and the 0x1c-byte
// value). tSystemGauge (tSystemGauge.h) has the same shape.
class tPowerGauge : public tGauge
{
public:
	tPowerGauge();	// 0x004c475c
	virtual ~tPowerGauge();	// 0x004c47d4; the deleting form is 0x004c47b8
	// 0x004c4838: tGauge's slot 41 (0x004c4088), then gives field_94 to field_ac (its slot 1);
	// builds a function-static object at 0x0092515a once (0x0040ce21 with the string at
	// 0x00854024, its destructor registered with atexit).
	virtual void vfunction42();

	tValue< float > field_ac;	// bound to the name at 0x0084f5ec
};

typedef char tPowerGauge_size_is_0xc8[ sizeof( tPowerGauge ) == 0xc8 ? 1 : -1 ];

#endif	// tPowerGauge_h
