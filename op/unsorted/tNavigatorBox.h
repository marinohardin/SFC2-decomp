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
#ifdef fn_00685000_cpp	// MATCH-ONLY: the unit of 0x00685320 alone, which expands the constructor
	tNavigatorBox() { fn_00688f90(); }
#endif
	virtual ~tNavigatorBox();
	virtual void vfunction8( const tRect *area );	// 0x00689380
	virtual void vfunction37( tAsset *asset );	// 0x00689260
	virtual void *vfunction41();	// 0x006875a0
	tNavigatorBox *scalar_deleting_destructor( unsigned char flags );
	virtual void vfunction1( long param_1 );	// 0x00688f30, tNotifiee's slot 0
	// HYPOTHESIS: a member of tNavigatorBox; 0x00688f30 calls it on the whole object.
	void fn_006890e0();
	// HYPOTHESIS: members of tNavigatorBox, by their use of +0x24, +0x34, +0xe8 and +0x114: the first
	// adds the tNavRect, the second scrolls the content to where it was moved.
	void fn_00688f90();
	void fn_006893c0();

	// HYPOTHESIS: set, the notifications are ignored.
	unsigned char field_114;
};

#endif	// tNavigatorBox_h
