//	tNavigatorBox.h: name from the RTTI; original file unknown.

#ifndef tNavigatorBox_h
#define tNavigatorBox_h 1

#include "unsorted/tControl.h"
#include "unsorted/tFleetEntry.h"	// tVisNotifiee

// The destructor (0x006875d0) stores two vftables, 0x007b7f34 (47 slots, as tControl's) and
// 0x007b7f28 for the tVisNotifiee at +0xe4, and expands tControl's destructor.
// HYPOTHESIS: only the members the destructors need.
class tNavigatorBox : public tControl, public tVisNotifiee
{
public:
	virtual ~tNavigatorBox();
	virtual void vfunction37( tAsset *asset );	// 0x00689260
	tNavigatorBox *scalar_deleting_destructor( unsigned char flags );
	virtual void vfunction1( long param_1 );	// 0x00688f30, tNotifiee's slot 0
	// HYPOTHESIS: a member of tNavigatorBox; 0x00688f30 calls it on the whole object.
	void fn_006890e0();

	// HYPOTHESIS: set, the notifications are ignored.
	unsigned char field_114;
};

#endif	// tNavigatorBox_h
