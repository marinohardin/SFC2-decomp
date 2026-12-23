//	tListBox_BigChat_Session.cpp: tListBox_BigChat_Session, a list box of chat.
// Evidence:  class (RTTI, vftable 0x007a1b00; original file unknown)

#include <windows.h>

#include "unsorted/tListBox_Base.h"
#include "unsorted/c_004bdd0d_Object.h"

// HYPOTHESIS: tListBox_BigChat (vftable 0x007a19f4) derives from tListBox_Base and adds the slot
// at +0x104; its vftable has the size of tListBox_News's.
class tListBox_BigChat : public tListBox_Base
{
public:
	virtual void vfunction66();
};

class tListBox_BigChat_Session : public tListBox_BigChat
{
public:
	virtual bool vfunction44( c_tListBox_Base_DrawItem *draw );
	virtual void vfunction66();
};

// MATCH-ONLY: the four sides are read bottom first, as in tListBox_Base::vfunction44: the shape of
// an inlined call; the original's helper and its name are not known.
inline void fn_004bdffc_SetRECT( RECT *r, int l, int t, int ri, int b )
{
	r->left = l;
	r->top = t;
	r->right = ri;
	r->bottom = b;
}

// HYPOTHESIS: the number of items the list box is filled up to.
extern unsigned int g_00924f50;

// FUNCTION: STARFLEETOP 0x004bdfce
// Adds empty items until the list box holds g_00924f50 of them.
void tListBox_BigChat_Session::vfunction66()
{
	unsigned int count = field_6C;
	if( count != g_00924f50 && count < g_00924f50 )
	{
		unsigned int missing = g_00924f50 - count;
		do
		{
			vfunction55( 0, -1, 0, -1 );
		}
		while( --missing );
	}
}

// HYPOTHESIS: draws the chat line at the item's index, without its trailing newline; false when
// the line is empty.
// FUNCTION: STARFLEETOP 0x004bdffc
bool tListBox_BigChat_Session::vfunction44( c_tListBox_Base_DrawItem *draw )
{
	c_004bd805_Entry *entry = g_004bdd0d_Object.fn_004bdf64( draw->field_08 );
	if( entry == 0 || entry->text.mStrLen() == 0 )
		return false;

	int color = entry->field_28;
	unsigned short *chars = entry->text.fn_00618920();
	int length = entry->text.mStrLen();
	if( length && chars[ length - 1 ] == '\n' )
		length--;

	RECT clip;
	fn_004bdffc_SetRECT( &clip, draw->field_04->left, draw->field_04->top, draw->field_04->right, draw->field_04->bottom );
	int width = draw->field_0C.right - draw->field_0C.left;
	int target = g_p00c68c24->fn_00673840();
	fn_005381a3( target, field_B0, width, draw->field_0C.left, draw->field_0C.top, color,
		field_B4, 4, chars, length, &clip, 0, 1 );
	return true;
}
