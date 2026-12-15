//	tVertGauge.h: tVertGauge, the vertical gauge.
// Evidence:  class (RTTI: tVertGauge is a tGauge; type descriptor 0x00853f68, vftables 0x007a3250
// and 0x007a3244 for the tVisNotifiee part at +0x64; original file unknown)

#ifndef tVertGauge_h
#define tVertGauge_h 1

#include "unsorted/tGauge.h"

// The destructor (0x004c3e84) jumps to tGauge's (0x004c3f8e). HYPOTHESIS: no members of its own
// (object size 0xac, tGauge's); the constructor is not identified.
// 0x004c3e51 (ret 4) overrides tGauge's slot 36: it runs tGauge's (0x004c4347) with its argument
// and clears the byte at +0xa1. It is not declared here: tGauge.h declares slot 36 without the
// argument (HYPOTHESIS: the asset, as tControl's slot 36).
class tVertGauge : public tGauge
{
public:
	virtual ~tVertGauge();	// 0x004c3e84; the deleting form is 0x004c3e68
};

typedef char tVertGauge_size_is_0xac[ sizeof( tVertGauge ) == 0xac ? 1 : -1 ];

#endif	// tVertGauge_h
