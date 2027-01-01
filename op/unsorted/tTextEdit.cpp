// Unit:      unsorted/tTextEdit.cpp
// Functions: 0x00697160 to 0x00697fd0, 19 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tTextEdit.h"
#include "unsorted/tAsset.h"
#include "unsorted/tSurface.h"
#include "unsorted/fn_006868b0.h"
#include "unsorted/tValueI.h"

// HYPOTHESIS: the types; 0x00697230 passes the first two by value and the third by address.
extern int g_00883600;
extern int g_00c69cf4;
extern c_00684c00 g_00c69c98;
extern unsigned int g_00c69c94;	// HYPOTHESIS: a colour that replaces the control's own when set

extern int fn_00692d40( const unsigned short *text, int font );

// FUNCTION: STARFLEETOP 0x00697160
tTextEdit::tTextEdit()
{
	field_1d8 = field_1da = 0;
	field_1e0 = 0;
	field_1e2 = 0;
	field_1dc = false;
	field_1dd = false;
}

// FUNCTION: STARFLEETOP 0x00697230
void tTextEdit::vfunction37( tAsset *asset )
{
	tControl::vfunction37( asset );
	tTextEditAsset *text = dynamic_cast< tTextEditAsset * >( asset );
	if ( text )
	{
		field_34.mSet( 0, 0, text->field_B0, text->field_B2 );
		{
			// The original destroys the copy before it goes on.
			fn_0068a440_Object copy( text->field_DC );
			field_114 = copy;
		}
		field_114.fn_0068a3d0( g_00c69cf4 );
		field_114.fn_0068a3d0( g_00883600 );
		field_150 = text->field_118;
		field_150.fn_00684cf0( g_00c69c98 );
		field_1e2 = text->field_148;
		m08 = text->field_B4;
		if ( m08.mStrLen() )
			fn_00684920( m08 );
	}
}

// HYPOTHESIS: the text shown: that of the value object the control follows, else an empty string. The
// int is its address.
// FUNCTION: STARFLEETOP 0x00697380
int tTextEdit::fn_00697380()
{
	if ( field_0x4 )
		return (int)&( (tValueI<tString> *)field_0x4 )->m18;

	static tString empty;
	empty = "";
	return (int)&empty;
}

// FUNCTION: STARFLEETOP 0x006973d0 _$E4

// HYPOTHESIS: hands the text to the value object the control follows.
// FUNCTION: STARFLEETOP 0x006973e0
void tTextEdit::fn_006973e0()
{
	if ( field_0x4 )
		( (tValueI<tString> *)field_0x4 )->vfunction2( field_1b0 );
}

// FUNCTION: STARFLEETOP 0x00697400
void tTextEdit::fn_00697400( int value )
{
	const tString &text = *(const tString *)value;
	if ( !( text == field_1b0 ) )
	{
		field_1b0 = text;
		field_1d8 = field_1da = field_1e0 = field_1b0.mStrLen();
		if ( field_0C && !field_34.mIsEmpty() )
			field_0C->vfunction32( &field_34 );
	}
}

// FUNCTION: STARFLEETOP 0x00697470
int tTextEdit::fn_00697470( unsigned short count )
{
	tString part = field_1b0.substr( 0, count );
	return fn_00692d40( part.mWideStr(), field_114.field_28[ 0 ] );
}

// FUNCTION: STARFLEETOP 0x006974f0
short tTextEdit::fn_006974f0( int x )
{
	unsigned short length = field_1b0.mStrLen();
	for ( unsigned short i = 0; i < length; i++ )
	{
		int left = fn_00697470( i );
		int right = fn_00697470( i + 1 );
		if ( left + ( (unsigned)( right - left ) >> 1 ) + 3 > (unsigned)x )
			return i;
	}
	return length;
}

// FUNCTION: STARFLEETOP 0x00697560
void tTextEdit::vfunction1( long param_1 )
{
	switch ( param_1 )
	{
	case 1:
		vfunction15( false );
		// falls through
	case 3:
		fn_00697400( fn_00697380() );
		break;
	}
}

// HYPOTHESIS: types a character at the caret, unless the text is at its limit or would no longer fit.
// FUNCTION: STARFLEETOP 0x006975a0
bool tTextEdit::fn_006975a0( int key )
{
	bool result = false;
	int length = field_1b0.mStrLen();
	if ( !field_1e2 || length < field_1e2 )
	{
		tString text;
		if ( field_1e0 == length )
		{
			text = field_1b0;
			text += (unsigned short)key;
		}
		else
		{
			tString typed( (unsigned short)key );
			text = field_1b0.substr( 0, field_1e0 ) + typed + field_1b0.substr( field_1e0, length - field_1e0 );
		}
		int width = fn_00692d40( text.mWideStr(), field_114.field_28[ 0 ] );
		if ( width <= field_34.mWidth() - 6 )
		{
			field_1b0 = text;
			field_1e0++;
			field_1d8 = field_1da = field_1e0;
			fn_006973e0();
			result = true;
		}
	}
	return result;
}

// HYPOTHESIS: deletes the selected part of the text.
// FUNCTION: STARFLEETOP 0x00697790
bool tTextEdit::fn_00697790()
{
	int length = field_1b0.mStrLen();
	if ( field_1da == length )
		field_1b0 = field_1b0.substr( 0, field_1d8 );
	else
		field_1b0 = field_1b0.substr( 0, field_1d8 ) + field_1b0.substr( field_1da, length - field_1da );
	field_1e0 = field_1da = field_1d8;
	fn_006973e0();
	return true;
}

// HYPOTHESIS: the editing keys when nothing is selected. Backspace and delete select one character
// and set the flag that asks for 0x00697790.
// FUNCTION: STARFLEETOP 0x006978b0
bool tTextEdit::fn_006978b0( int key, int *flag )
{
	int length = field_1b0.mStrLen();
	switch ( key )
	{
	case 28:
		if ( field_1e0 > 0 )
			field_1d8 = field_1da = field_1e0 = field_1e0 - 1;
		return true;
	case 29:
		if ( field_1e0 < length )
			field_1d8 = field_1da = field_1e0 = field_1e0 + 1;
		return true;
	case 127:
		if ( field_1e0 < length )
		{
			field_1d8 = field_1e0;
			field_1da = field_1e0 + 1;
			*flag = 1;
		}
		return true;
	case 1:
		field_1e0 = field_1d8 = field_1da = 0;
		return true;
	case 4:
		field_1e0 = field_1d8 = field_1da = length;
		return true;
	case 8:
		if ( field_1e0 > 0 )
		{
			field_1da = field_1e0;
			field_1d8 = field_1e0 = field_1e0 - 1;
			*flag = 1;
		}
		return true;
	}
	return false;
}

// HYPOTHESIS: the editing keys when a part of the text is selected. The arrows, home and end drop
// the selection; backspace and delete set the flag that asks for 0x00697790.
// FUNCTION: STARFLEETOP 0x00697a40
bool tTextEdit::fn_00697a40( int key, int *flag )
{
	switch ( key )
	{
	case 28:
		field_1da = field_1e0 = field_1d8;
		return true;
	case 29:
		field_1d8 = field_1e0 = field_1da;
		return true;
	case 1:
		field_1e0 = field_1d8 = field_1da = 0;
		return true;
	case 4:
		field_1e0 = field_1d8 = field_1da = field_1b0.mStrLen();
		return true;
	case 8:
	case 127:
		*flag = 1;
		return true;
	}
	return true;
}

// FUNCTION: STARFLEETOP 0x00697b70
bool tTextEdit::vfunction31( c_tListBox_Base_Event *event )
{
	if ( event->field_00 != 8 )
		return tControl::vfunction31( event );

	// The cast: the original tests the low byte of slot 10's result.
	if ( (unsigned char)vfunction10() )
	{
		int key = event->field_04 & 0xffff;
		if ( key != 9 && key != 13 && key != 27 )
		{
			bool result;
			int printable = key >= 32 && key != 127;
			int flag = printable && field_1d8 != field_1da;
			if ( field_1d8 != field_1da )
				result = fn_00697a40( key, &flag );
			else if ( !flag )
				result = fn_006978b0( key, &flag );
			if ( flag )
				result = fn_00697790();
			if ( printable )
				result = fn_006975a0( key );
			if ( result && field_0C && !field_34.mIsEmpty() )
				field_0C->vfunction32( &field_34 );
			return result;
		}
		field_1da = field_1d8 = field_1e0;
		if ( field_0C && !field_34.mIsEmpty() )
			field_0C->vfunction32( &field_34 );
	}
	return false;
}

// FUNCTION: STARFLEETOP 0x00697cb0
void tTextEdit::vfunction44( tPoint pt )
{
	if ( !field_1dc && !field_1dd )
	{
		// The casts: the original tests the low byte of slot 10's result.
		if ( !(unsigned char)vfunction10() )
		{
			if ( vfunction2( this ) )
				vfunction12();
			field_1d8 = 0;
			field_1da = field_1e0;
		}
		else
			field_1d8 = field_1da = field_1e0;
		if ( (unsigned char)vfunction10() )
		{
			field_1e0 = fn_006974f0( pt.x - field_34.left );
			if ( field_0C && !field_34.mIsEmpty() )
				field_0C->vfunction32( &field_34 );
			field_1dd = true;
			field_1de = field_1e0;
		}
	}
}

// FUNCTION: STARFLEETOP 0x00697d80
void tTextEdit::vfunction45( tPoint pt )
{
	if ( (unsigned char)vfunction10() )
		field_1dd = false;
}

// FUNCTION: STARFLEETOP 0x00697da0
void tTextEdit::vfunction46( tPoint pt )
{
	// The cast: the original tests the low byte of slot 10's result.
	if ( field_1dd && (unsigned char)vfunction10() )
	{
		int x = pt.x - field_34.left;
		field_1e0 = x >= 0 ? fn_006974f0( x ) : fn_006974f0( 0 );
		if ( field_1e0 >= field_1de )
			field_1da = field_1e0;
		if ( field_1e0 <= field_1de )
			field_1d8 = field_1e0;
		if ( field_0C && !field_34.mIsEmpty() )
			field_0C->vfunction32( &field_34 );
	}
}

// HYPOTHESIS: fills the selected part of the text with the selection's colour.
// FUNCTION: STARFLEETOP 0x00697e20
void tTextEdit::fn_00697e20( const tRect *area )
{
	// The cast: the original tests the low byte of slot 10's result.
	if ( field_1da != field_1d8 && (unsigned char)vfunction10() )
	{
		tSurface *surface = field_14;
		unsigned int color = g_00c69c94;
		if ( !color )
			color = *(unsigned int *)field_150.field_00;
		tRect rect = field_34;
		rect.left += fn_00697470( field_1d8 ) + 3;
		rect.right = field_34.left + fn_00697470( field_1da ) + 3;
		rect.top = field_34.top + 3;
		rect.bottom = field_34.bottom - 3;
		if ( !( color & 0x80000000 ) )
			color &= 0xff;
		surface->fn_006755b0( (unsigned short)color, &rect, area, 1, 0, 0 );
	}
}

// HYPOTHESIS: draws the caret, two pixels wide, when nothing is selected.
// FUNCTION: STARFLEETOP 0x00697f10
void tTextEdit::fn_00697f10( const tRect *area )
{
	if ( field_1da == field_1d8 )
	{
		unsigned int color = field_114.field_28[ 1 ];
		int x = fn_00697470( field_1e0 ) + field_34.left + 2;
		int top = field_34.top + 3;
		int bottom = field_34.bottom - 3;
		field_14->fn_006757f0( (unsigned short)( ( color & 0x80000000 ) ? color : ( color & 0xff ) ),
			x, top, x, bottom, 1, area );
		field_14->fn_006757f0( (unsigned short)( ( color & 0x80000000 ) ? color : ( color & 0xff ) ),
			x + 1, top, x + 1, bottom, 1, area );
	}
}

// FUNCTION: STARFLEETOP 0x00697fd0
void tTextEdit::vfunction8( const tRect *area )
{
	if ( field_14 )
	{
		tRect clip = field_34;
		clip.mClip( area );
		if ( !clip.mIsEmpty() )
		{
			fn_00697e20( area );
			tRect place = field_34;
			place.left += 3;
			place.right -= 3;
			field_114.fn_0068a7f0( this, field_1b0, fn_006868b0( &place ), area );
			// The cast: the original tests the low byte of slot 10's result.
			if ( (unsigned char)vfunction10() )
				fn_00697f10( area );
		}
	}
}
