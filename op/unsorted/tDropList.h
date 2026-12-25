//	tDropList.h: tDropList, the drop-down list control.
// Evidence:  class (RTTI: tDropList is a tValueBtn, tButton, tControl, tVisStateObject, tVisObject,
// tObjBase and a tVisNotifiee, tNotifiee; vftable 0x007a2e38, 47 slots, and 0x007a2e2c, 2 slots,
// for the tVisNotifiee part at +0x110; constructor 0x004c16ef, destructor 0x004c19c7; original
// file unknown). Object size 0x1e8 (fn_004c16ba allocates it).

#ifndef tDropList_h
#define tDropList_h 1

#include <vector>

#include "unsorted/tValueBtn.h"
#include "unsorted/fn_004c229e_owner.h"
#include "unsorted/fn_005717f7_vector.h"

class tAsset;
class tDropItem;

// MATCH-ONLY: a vector of items that is destroyed through the one destructor the linker left for
// every vector of pointers (0x00571a7a), with the library members the list's functions use.
struct tDropList_Items : public fn_005717f7_vector
{
	typedef tDropItem **iterator;
	iterator begin() { return (iterator)m_first; }
	iterator end() { return (iterator)m_last; }
	unsigned int size() const { return m_first == 0 ? 0 : (tDropItem **)m_last - (tDropItem **)m_first; }
};

// MATCH-ONLY: the original's member at +0x1a0 is a tListData (unsorted/tDropListData.h): the
// constructor (0x004c16ef) expands tListData's there, before it builds field_1cc. Its five words are
// declared one by one below, so the bytes that follow them run that constructor.
struct tDropList_Bytes1bc
{
	tDropList_Bytes1bc( void *listData );

	unsigned char field_00[ 0x1cc - 0x1bc ];
};

class tDropList : public tValueBtn
{
public:
	tDropList();	// 0x004c16ef
	// No destructor is declared: the compiler's (0x004c19c7, the deleting form 0x004c19ab) stores
	// no vtable pointer.

	// Slots 1 to 36 are tObjBase's; the slot n of the vftable is vfunction(n+1). Slots 37 to 47
	// are tControl's (tControl.h); only the ones tDropList overrides are declared again.
	virtual void vfunction8( const tRect *area );	// 0x004c1a25
	virtual bool vfunction31( c_tListBox_Base_Event *event );	// 0x004c1aa4
	// 0x004c15d3: HYPOTHESIS: loads the list from its asset (one argument, ret 4), as
	// tVisObject's slot 37 does.
	virtual void vfunction37( tAsset *asset );
	// 0x004c1ab0: posts the message field_1ac when the list is open and closes it
	// (fn_004c1d76), else posts it, marks the list open and fills it (fn_004c1b21).
	virtual void vfunction43( tPoint pt );
	// 0x004c1e05, slot 0 of the tNotifiee part at +0x110: the list data changed, was set, shown
	// or hidden.
	virtual void vfunction1( long param_1 );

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
	tDropList_Items field_17c;
	unsigned char field_18c;	// the list is open (0x004c1ab0 sets it, 0x004c1d76 clears it)
	tRect field_18e;	// the closed rectangle, copied back to +0x34 by 0x004c1d76
	int field_198;	// HYPOTHESIS: the first entry shown (0x004c1b21)
	int field_19c;	// HYPOTHESIS: the last entry shown (0x004c1b21)
	int field_1a0;	// the constructor sets 1; HYPOTHESIS: the selected entry (0x004c1b21)
	int field_1a4;	// the constructor sets 0x19; HYPOTHESIS: the number of entries shown
	int field_1a8;	// the id of the message fn_004c1dcb posts
	int field_1ac;	// the id of the message vfunction43 (0x004c1ab0) posts
	// The list's entries. HYPOTHESIS: they are tStrings: 0x004c1b21 reads a vector of 0x28-byte
	// entries, tString's size, and measures each. The constructor clears it.
	std::vector< tString > *field_1b0;
	int field_1b4;	// the constructor clears it
	int field_1b8;	// the constructor clears it
	tDropList_Bytes1bc field_1bc;
	// HYPOTHESIS: an object of 0x1c bytes whose real class is not known: the constructor builds it
	// with 0x004c2292, the destructor ends it with 0x005d80e0 and 0x004ce434, 0x004c15d3 sets it up
	// with 0x004c22b0 and 0x004c1b21 measures an entry with 0x004c22e8.
	fn_004c229e_owner field_1cc;
};

typedef char tDropList_size_is_0x1e8[ sizeof( tDropList ) == 0x1e8 ? 1 : -1 ];

#endif	// tDropList_h
