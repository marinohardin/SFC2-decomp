//	tPPDPanel.h: tPPDPanel, the area 6 panel of a PPD weapon.
// Evidence:  class (RTTI .?AVtPPDPanel@@, parent tArea6Panel, vtable 0x007a0584; original file
//            unknown)

#ifndef tPPDPanel_h
#define tPPDPanel_h 1

#include "unsorted/tArea6Panel.h"

// Size 12 (RTTI class recovery): tArea6Panel's, no member of its own. Slot 0 is the deleting
// destructor the linker shares with tMultiPhaserAPanel (0x0049370a); slot 5 keeps tArea6Panel's
// empty body.
// HYPOTHESIS: the constructor (0x00490100) takes the weapon, as the other area 6 panels' do;
// its arguments are not recovered, so it is not declared yet.
class tPPDPanel : public tArea6Panel
{
public:
	virtual void vfunction5( int *p );					// slot 4, 0x00490194
	// Slot 6 (0x0049152a): the A6_Photon_Gauge items for the weapon's mode (its slot at +0x19c).
	virtual void vfunction7();
};

typedef char tPPDPanel_size_is_0xc[ sizeof( tPPDPanel ) == 0xc ? 1 : -1 ];

#endif // tPPDPanel_h
