//	tDropItem.h: tDropItem, one entry of an open drop-down list.
// Evidence:  class (RTTI: tDropItem is a tButton, tControl, tVisStateObject, tVisObject, tObjBase;
// vftable 0x007a308c, 47 slots; constructor 0x004c1ef5, destructor 0x004c20e0; original file
// unknown). Object size 0x1ac (0x004c1b21 allocates it).

#ifndef tDropItem_h
#define tDropItem_h 1

#include "unsorted/tValueBtn.h"
#include "unsorted/fn_004c229e_owner.h"
#include "unsorted/t_004ce434.h"

class tDropList;

// MATCH-ONLY: makes the member's cleanup, 0x004ce434, run as a member destructor.
class fn_004c2095_member : public t_004ce434
{
public:
	~fn_004c2095_member() { fn_004ce434(); }
};

// HYPOTHESIS: the class is not known; it is the one fn_004c229e_owner.h describes (0x004c229e is
// called on it), declared here with its constructor and destructor.
// MATCH-ONLY: a twin of tDropItem.cpp's fn_004c2095_object, whose destructor is the out-of-line
// copy (0x004c2095); tDropItem's destructor (0x004c20e0) expands this one.
class fn_004c2095_twin
{
public:
	fn_004c2095_twin();	// 0x004c2292
	~fn_004c2095_twin();	// expanded; defined in tDropItem.cpp
	// 0x004c230c: HYPOTHESIS: draws a text on the surface, inside the area, at the rectangle.
	void fn_004c230c( tSurface *surface, const tRect *area, const tRect *rect, const tString *text );

	fn_004c2095_member m_00;
	unsigned char field_04[ 0x1c - 0x04 ];	// the size is fn_004c229e_owner's
};

// HYPOTHESIS: the object of 0x3c bytes that 0x0068a440 builds (see tDisableToggle.h): a tString
// and 0x14 bytes; it is destroyed as a tString.
class c_0068a440
{
public:
	c_0068a440();	// 0x0068a440

	tString field_00;
	unsigned char field_28[ 0x3c - 0x28 ];
};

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

	tDropList *field_110;	// the list the entry belongs to
	int field_114;	// the entry's index
	c_0068a440 field_118;
	tString field_154;	// the text
	c_tScrollBar_FieldA8 *field_17c;	// the list's image 0
	c_tScrollBar_FieldA8 *field_180;	// the list's image 6: the left end
	c_tScrollBar_FieldA8 *field_184;	// the list's image 5: the middle, drawn field_18c times
	c_tScrollBar_FieldA8 *field_188;	// the list's image 4: the right end
	int field_18c;
	fn_004c2095_twin field_190;
};

typedef char tDropItem_size_is_0x1ac[ sizeof( tDropItem ) == 0x1ac ? 1 : -1 ];

#endif	// tDropItem_h
