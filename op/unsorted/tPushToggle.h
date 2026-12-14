//	tPushToggle.h: tPushToggle, the button that stays down until pressed again.
// Evidence:  class (RTTI: tPushToggle is a tValueBtn; vftable 0x007a4084, and 0x007a4078 for the
// tVisNotifiee part at +0x110; constructor 0x004c8f4e, destructor 0x004c8fcd, deleting destructor
// 0x004c8fb1; original file unknown). Object size 0x184 (the factory at 0x004c8f19 allocates it).

#ifndef tPushToggle_h
#define tPushToggle_h 1

#include "unsorted/tValueBtn.h"

// Its overrides (vfunction8 0x004c91b0, vfunction37 0x004c90c9, vfunction39 0x004c8f9e,
// vfunction42 0x004c9015, vfunction43 0x004c9095, vfunction47 0x004c8f92) are of slots that
// tValueBtn.h does not declare yet (tButton is declared on tVisObject, not on tControl).
class tPushToggle : public tValueBtn
{
public:
	tPushToggle();	// 0x004c8f4e
	void fn_004c8f92();
	void fn_004c8f9e();

	// HYPOTHESIS: an 8-byte member the constructor builds with 0x005298a6 (which only returns
	// this); the type is not known.
	unsigned char field_17c[ 0x184 - 0x17c ];
};

typedef char tPushToggle_size_is_0x184[ sizeof( tPushToggle ) == 0x184 ? 1 : -1 ];

#endif	// tPushToggle_h
