//	tSFCRadio.h: tSFCRadio, the game's group of radio buttons.
// Evidence:  class (RTTI: tSFCRadio is a tRadioGroup; vftable 0x007a1f9c; destructor 0x004bf0a2;
// original file unknown)

#ifndef tSFCRadio_h
#define tSFCRadio_h 1

#include "unsorted/tFleetEntry.h"	// tRadioGroup

class tVarImageBtn;

// The destructor (0x004bf0a2) stores no vftable: it only destroys the tVisNotifiee part at +0xd4
// and the tVisGroup part, as an implicit one does, so none is declared. Its constructor
// is only seen inlined, in tTallyGroup's (0x004bf2f8), which calls tRadioGroup's directly.
class tSFCRadio : public tRadioGroup
{
public:
	// HYPOTHESIS: inline in tTallyGroup's constructor (0x004bf2f8), which stores field_110 before
	// the vftables, as a base constructor's member initializer does.
	tSFCRadio( int aMax ) : field_110( aMax ) {}
	// Inline in the factory 0x004bef4d, which stores field_110 after the vftables.
	tSFCRadio() { field_110 = 99999; }

	// 0x004bf0e0, in the vftable: on a press (message type 9) of another button than the one at
	// +0x104 it calls fn_004bf1d1; on a press of that one it asks the button's tFlasher part (a
	// dynamic_cast from tValueBtn) to stop; then it calls tRadioGroup's (0x0067e7d0).
	bool vfunction31_for_tVisGroup( int *param_1 );
	// 0x004bf152: tTransporterPanel's constructor (0x004931c2) calls it on its tSFCRadio and casts
	// the result from tVarImageBtn. HYPOTHESIS: finds the group's button with the given name.
	tVarImageBtn *fn_004bf152( long arg1 );
	// HYPOTHESIS: called by 0x004bf0e0 and 0x004bf200 on this group before the selection changes.
	void fn_004bf1d1();
	// HYPOTHESIS: in the vftable, its slot not placed: selects the n-th button (1 to field_110),
	// stores it at +0x104 and n at +0x10c.
	void fn_004bf200( int n );

	int field_110;	// the highest index 0x004bf200 accepts; tTallyGroup's constructor sets 99999
};

typedef char tSFCRadio_size_is_0x114[ sizeof( tSFCRadio ) == 0x114 ? 1 : -1 ];

#endif	// tSFCRadio_h
