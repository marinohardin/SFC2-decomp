//	tDropItem.h: tDropItem, one entry of an open drop-down list.
// Evidence:  class (RTTI: tDropItem is a tButton, tControl, tVisStateObject, tVisObject, tObjBase;
// vftable 0x007a308c, 47 slots; constructor 0x004c1ef5, destructor 0x004c20e0; original file
// unknown). Object size 0x1ac (0x004c1b21 allocates it).

#ifndef tDropItem_h
#define tDropItem_h 1

#include "unsorted/tValueBtn.h"
#include "unsorted/fn_004c229e_owner.h"

class tDropList;

class tDropItem : public tButton
{
public:
	// 0x004c1ef5. HYPOTHESIS: the parameters' meaning, from the call in 0x004c1b21: the position,
	// the object that measures the text, the text, the entry's index, four images of the list's
	// tSpriteCntl, the list and the width of the widest entry.
	tDropItem( tPoint pt, fn_004c229e_owner *measure, const tString *text, int index, void *image0,
		void *image6, void *image5, void *image4, tDropList *list, int width );
	virtual ~tDropItem();	// 0x004c20e0; the deleting form is 0x004c20c4

	virtual void vfunction8( const tRect *area );	// 0x004c2190
	virtual void vfunction43( tPoint pt );	// 0x004c217c

	unsigned char field_110[ 0x1ac - 0x110 ];	// HYPOTHESIS: not read by any function written so far
};

typedef char tDropItem_size_is_0x1ac[ sizeof( tDropItem ) == 0x1ac ? 1 : -1 ];

#endif	// tDropItem_h
