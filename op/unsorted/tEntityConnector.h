//	tEntityConnector.h: tEntityConnector, a connector (RTTI: base tConnector).
// Evidence:  class (RTTI; original file unknown)

#ifndef tEntityConnector_h
#define tEntityConnector_h 1

#include "unsorted/tConnector.h"
#include "unsorted/tValueI.h"
#include "Tiger/tstring.h"

// The constructor 0x004960ba calls tConnector's (0x0047f8af), builds six tValueI<tString> at
// +0x28 (0x40 bytes each: `eh vector constructor iterator` with 0x0043d2ef and 0x0043ac79),
// zeroes the dword at +0x1c0, sets the vftable 0x007a08bc and fills the six values and the six
// dwords at +0x1a8 in one loop. The destructor 0x00496179 destroys the six values and calls
// ~tConnector (0x00671710). The vftable has tConnector's three slots. Size 0x1c4 (RTTI's
// estimate).
// HYPOTHESIS: +0x1c0 is the record 0x00496253 reads (a flag byte at +0x19, six values at +0x1bc).
class tEntityConnector : public tConnector
{
public:
	tEntityConnector();
	virtual ~tEntityConnector();

	tValueI<tString> field_28[6];
	long field_1a8[6];
	void *field_1c0;
};

typedef char tEntityConnector_size_is_0x1c4[ sizeof( tEntityConnector ) == 0x1c4 ? 1 : -1 ];

#endif	// tEntityConnector_h
