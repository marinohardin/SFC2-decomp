//	tDropList.h: tDropList, the drop-down list control.
// Evidence:  class (RTTI: tDropList is a tValueBtn, tButton, tControl, tVisStateObject, tVisObject,
// tObjBase and a tVisNotifiee, tNotifiee; vftable 0x007a2e38, 47 slots, and 0x007a2e2c, 2 slots,
// for the tVisNotifiee part at +0x110; constructor 0x004c16ef, destructor 0x004c19c7; original
// file unknown). Object size 0x1e8 (fn_004c16ba allocates it).

#ifndef tDropList_h
#define tDropList_h 1

#include <vector>

#include "unsorted/tValueBtn.h"

class tAsset;
class tDropItem;

class tDropList : public tValueBtn
{
public:
	tDropList();	// 0x004c16ef
	virtual ~tDropList();	// 0x004c19c7; the deleting form is 0x004c19ab

	// Slots 1 to 36 are tObjBase's; the slot n of the vftable is vfunction(n+1). Slots 37 to 47
	// are tControl's and tValueBtn's, declared here (as tPushBtnBase.h does) until tButton is
	// declared on tControl.
	virtual void vfunction8( const tRect *area );	// 0x004c1a25
	virtual bool vfunction31( c_tListBox_Base_Event *event );	// 0x004c1aa4
	// 0x004c15d3: HYPOTHESIS: loads the list from its asset (one argument, ret 4), as
	// tVisObject's slot 37 does.
	virtual void vfunction37( tAsset *asset );
	virtual void vfunction38();
	virtual void vfunction39();
	virtual void vfunction40();
	virtual void *vfunction41();	// HYPOTHESIS: the type pointed to is not known
	virtual void vfunction42();
	// 0x004c1ab0: posts the message field_1ac when the list is open and closes it
	// (fn_004c1d76), else posts it, marks the list open and fills it (fn_004c1b21).
	virtual void vfunction43( tPoint pt );
	virtual void vfunction44( tPoint pt );
	virtual void vfunction45( tPoint pt );
	virtual void vfunction46();
	virtual void vfunction47();

	// 0x004c1b21: when the list is open, deletes its items and creates one tDropItem
	// (0x1ac bytes) for each visible entry of field_1b0, passing a tPoint by value.
	void fn_004c1b21();
	// 0x004c1d76: closes the list: clears field_18c, calls slot 18 (+0x44) of each item and
	// takes the rectangle back from field_18e.
	void fn_004c1d76();
	// 0x004c1dcb: posts a message (0x0046aa2b) with the id field_1a8 and the value given, then
	// closes the list.
	void fn_004c1dcb( int value );

	// HYPOTHESIS: the items while the list is open: 0x004c1b21 deletes them (slot 3 with 1),
	// erases them (0x00425ed6) and pushes the new ones (0x00534e70).
	std::vector< tDropItem * > field_17c;
	unsigned char field_18c;	// the list is open (0x004c1ab0 sets it, 0x004c1d76 clears it)
	tRect field_18e;	// the closed rectangle, copied back to +0x34 by 0x004c1d76
	int field_198;	// HYPOTHESIS: the first entry shown (0x004c1b21)
	int field_19c;	// HYPOTHESIS: the last entry shown (0x004c1b21)
	int field_1a0;	// the constructor sets 1; HYPOTHESIS: the selected entry (0x004c1b21)
	int field_1a4;	// the constructor sets 0x19; HYPOTHESIS: the number of entries shown
	int field_1a8;	// the id of the message fn_004c1dcb posts
	int field_1ac;	// the id of the message vfunction43 (0x004c1ab0) posts
	// HYPOTHESIS: the list's entries: 0x004c1b21 reads a vector of 0x28-byte entries at its +0x4
	// and +0x8. The constructor clears it.
	void *field_1b0;
	int field_1b4;	// the constructor clears it
	int field_1b8;	// the constructor clears it
	unsigned char field_1bc[ 0x1cc - 0x1bc ];
	// HYPOTHESIS: an object of 0x1c bytes whose class is not known: the constructor builds it with
	// 0x004c2292, the destructor ends it with 0x005d80e0 and 0x004ce434, 0x004c15d3 sets it up
	// with 0x004c22b0 and 0x004c1b21 measures an entry with 0x004c22e8.
	unsigned char field_1cc[ 0x1e8 - 0x1cc ];
};

typedef char tDropList_size_is_0x1e8[ sizeof( tDropList ) == 0x1e8 ? 1 : -1 ];

#endif	// tDropList_h
