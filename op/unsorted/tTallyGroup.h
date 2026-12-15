//	tTallyGroup.h: tTallyGroup, a radio group whose buttons count.
// Evidence:  class (RTTI: tTallyGroup is a tSFCRadio; vftable 0x007a2118, and 0x007a210c for the
// tVisNotifiee part at +0xd4; constructor 0x004bf2f8, destructor 0x004bf341; original file
// unknown)

#ifndef tTallyGroup_h
#define tTallyGroup_h 1

#include "unsorted/tSFCRadio.h"

// The constructor (0x004bf2f8) builds tRadioGroup, clears +0x114, sets +0x110 to 99999 and
// stores both vftables. The destructor (0x004bf341) stores no vftable, as tSFCRadio's.
class tTallyGroup : public tSFCRadio
{
public:
	tTallyGroup();

	int field_114;	// HYPOTHESIS: cleared by the constructor; no other use read
};

typedef char tTallyGroup_size_is_0x118[ sizeof( tTallyGroup ) == 0x118 ? 1 : -1 ];

#endif	// tTallyGroup_h
