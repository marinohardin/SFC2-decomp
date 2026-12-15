//	tMarineGroup.h: tMarineGroup, the radio group of the marine buttons.
// Evidence:  class (RTTI: tMarineGroup is a tTallyGroup; destructor 0x004bf43a; original file
// unknown)

#ifndef tMarineGroup_h
#define tMarineGroup_h 1

#include "unsorted/tTallyGroup.h"

// The destructor (0x004bf43a) stores no vftable, as tSFCRadio's. No member of its own is read.
class tMarineGroup : public tTallyGroup
{
public:
	// 0x004bf478, in the vftable: calls tRadioGroup's (0x0067e7d0); when that returns true for a
	// press (message type 9), it sends message 0x1007b, releases the button at +0x104 through
	// its slot 20 and clears +0x104, +0x108 and +0x10c.
	bool vfunction31_for_tVisGroup( int *param_1 );
};

// HYPOTHESIS: the size; no allocation of the class has been read.
typedef char tMarineGroup_size_is_0x118[ sizeof( tMarineGroup ) == 0x118 ? 1 : -1 ];

#endif	// tMarineGroup_h
