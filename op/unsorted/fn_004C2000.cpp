// Unit:      unsorted/fn_004C2000.cpp
// Functions: 0x004c2264 to 0x004c2410, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// MATCH-ONLY: this unit emits the claimed copy of tRect::mClip (0x004c2410), see tVisObject.h.
#define TRECT_CLIP_OUT_OF_CLASS
#include "unsorted/tValueBase.h"

// The class is in unsorted/fn_004c2264_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_004c2264_owner.h"









// FUNCTION: STARFLEETOP 0x004c2264
void fn_004c2264_owner::fn_004c2264(int a1, int a2)
{
	m_20 = a1;
	m_24 = a2;
}

// The class is in unsorted/fn_004c2275_owner.h; empty lines keep the line numbers.
#include "unsorted/fn_004c2275_owner.h"










// FUNCTION: STARFLEETOP 0x004c2275
void fn_004c2275_owner::fn_004c2275(int a1)
{
	m_28 = a1;
	fn_006712c0(6, 0);
}

inline void fn_004c2275_owner::body_004c2288()
{
	fn_006712c0(6, 0);
}

#include "unsorted/fn_004cf594_class.h"

// FUNCTION: STARFLEETOP 0x004c2288
void fn_004cf594_class::fn_004c2288()
{
	((fn_004c2275_owner *)this)->body_004c2288();
}

#include "unsorted/fn_004c229e_owner.h"
#include "unsorted/tDropItem.h"

// FUNCTION: STARFLEETOP 0x004c2292
fn_004c2095_twin::fn_004c2095_twin()
	: m_00()
{
}

// FUNCTION: STARFLEETOP 0x004c229e
fn_004c229e_owner * fn_004c229e_owner::fn_004c229e(int a1)
{
	fn_004ce4ea(a1);
	return this;
}

#include "Tiger/tstring.h"
#include "Tiger/tgStrMgr.h"
#include "unsorted/tBitmapFontEx.h"
#include "unsorted/tVisObject.h"

extern tStrMgrCore g_0092e458;

// FUNCTION: STARFLEETOP 0x004c22b0
void fn_004c229e_owner::fn_004c22b0( int a1, int a2, const char *name, int a4 )
{
	// MATCH-ONLY: the empty body at 0x005d80e0, called with the object in ecx, as the destructor does.
	typedef void (__fastcall *fn_005d80e0_Call)( void * );
	((fn_005d80e0_Call)fn_005d80e0)( this );
	int index = g_0092e458.mGetStringIndex( name );
	const tString &font = g_0092e458.mGetGrpStr( index, 0 );
	fn_004ce447( font, a1, a2 );
}

// FUNCTION: STARFLEETOP 0x004c22e8
int fn_004c229e_owner::fn_004c22e8( const tString &text )
{
	tBitmapFontEx *font = (tBitmapFontEx *)m_00.field_00;
	if ( font )
		return font->vfunction3( ((tString &)text).mWideStr(), -1 );
	return 0;
}

#include <windows.h>
#include <wchar.h>
#include "unsorted/tDropItem.h"
#include "unsorted/tListBox_Base.h"	// fn_005381a3, c_00c68c24_Object

// Draws the text on one line, centred between the rectangle's top and bottom.
// FUNCTION: STARFLEETOP 0x004c230c
void fn_004c2095_twin::fn_004c230c( tSurface *surface, const tRect *area, const tRect *rect, const tString *text )
{
	// HYPOTHESIS: the object is the one fn_004c229e_owner.h describes; its members are named there.
	fn_004c229e_owner *self = (fn_004c229e_owner *)this;
	tRect visible( *rect );
	visible.mClip( area );
	if ( !visible.mIsEmpty() )
	{
		RECT clip;
		clip.left = visible.left;
		clip.top = visible.top;
		clip.right = visible.right;
		clip.bottom = visible.bottom;
		unsigned short *string = ((tString *)text)->mWideStr();
		int length = wcslen( string );
		int color = self->m_0c;
		tBitmapFontEx *font = (tBitmapFontEx *)self->m_00.field_00;
		int offsetX = self->m_04;
		int offsetY = self->m_08;
		int style = self->m_18;
		int x = rect->left;
		int height = font->vfunction5();
		int y = rect->top + ( ( rect->mHeight() - height + 1 ) >> 1 );
		int target = g_p00c68c24->fn_00673840();
		fn_005381a3( target, font, rect->mWidth(), x + offsetX, y + offsetY, color, style, 4, string, length,
			&clip, 0, 1 );
	}
}

// MATCH-ONLY: takes the address of tRect::mClip so that this unit emits its out-of-line copy
// (0x004c2410).
void (tRect::*fn_004c2410_mClip())( const tRect * )
{
	return &tRect::mClip;
}
