// Unit:      unsorted/fn_00692000.cpp
// Functions: 0x006920a0 to 0x00692ff0, 20 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#define TUNIFONT_DTOR_OUT_OF_LINE	// MATCH-ONLY: see Tiger/tUniFont.h
#define fn_00692000_cpp	// MATCH-ONLY: see unsorted/tSurface.h
#include "unsorted/tDrawHTML.h"
#include "unsorted/tFontDraw.h"
#include "unsorted/tSurface.h"

// HYPOTHESIS: the parser's first virtual function takes a character of the text. tHtmlParserBase
// declares only its destructor, so the call goes through this stand-in for the vftable.
class fn_00692620_Slots
{
public:
	virtual void vfunction1( unsigned short c );
};

// Parses a wide text into a new page: tags, entities and plain characters.
// FUNCTION: STARFLEETOP 0x00692620
fn_0068d830_Item *tHtmlParser::fn_00692620( iBasicStringElement *text )
{
	f_04 = (char *)text;
	f_08 = text;
	f_38 = 0;
	f_3c = 1;
	f_40 = (fn_0068d830_Item *)new tDrawHTML;
	while ( *f_08 )
	{
		if ( *f_08 == '<' )
			fn_006920a0();
		else if ( *f_08 == '&' )
			fn_0068f760();
		else
		{
			( (fn_00692620_Slots *)this )->vfunction1( *f_08 );
			f_08++;
		}
	}
	return f_40;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006926e0_owner
{
public:
	void body_006926e0(int a1, int a2, int a3, int a4);

	char	pad00[0x98];
	int	m_98;
	char	pad9c[0x4];
	int	m_a0;
};

inline void fn_006926e0_owner::body_006926e0(int a1, int a2, int a3, int a4)
{
	m_98 = a2;
	m_a0 = a4;
}

#include "unsorted/fn_0068ff60_Root.h"

// FUNCTION: STARFLEETOP 0x006926e0
void fn_0068ff60_Root::fn_006926e0( tDir dir )
{
	((fn_006926e0_owner *)this)->body_006926e0(((int *)&dir)[0], ((int *)&dir)[1], ((int *)&dir)[2], ((int *)&dir)[3]);
}

#include <memory>

#include "unsorted/fn_00692720_vector.h"













// FUNCTION: STARFLEETOP 0x00692720
fn_00692720_vector::entry *fn_00692720_vector::fn_00692720( const entry *first, const entry *last, entry *dest )
{
	for( ; first != last; ++dest, ++first )
		std::_Construct( dest, *first );
	return dest;
}

// FUNCTION: STARFLEETOP 0x00692760
void fn_00692720_vector::fn_00692760( entry *dest, unsigned int count, const entry &value )
{
	for( ; 0 < count; --count, ++dest )
		std::_Construct( dest, value );
}

unsigned int fn_00692e40( unsigned int value );
tFontDraw::eFontDrawFmt fn_00692e50( int font );

// HYPOTHESIS: inline helpers of the next two functions: a rectangle in ints, and its clipping.
inline void fn_006927e0_Set( tGLRectI &to, int left, int top, int right, int bottom )
{
	to.left = left;
	to.top = top;
	to.right = right;
	to.bottom = bottom;
}

inline bool fn_006927e0_IsEmpty( const tGLRectI &rect )
{
	return rect.left >= rect.right || rect.top >= rect.bottom;
}

inline void fn_006927e0_Clip( tGLRectI &to, int left, int top, int right, int bottom )
{
	if ( to.left < left )
		to.left = left;
	if ( to.top < top )
		to.top = top;
	if ( to.right > right )
		to.right = right;
	if ( to.bottom > bottom )
		to.bottom = bottom;
}

// Draws a text at a position, clipped to the surface and to the area.
// FUNCTION: STARFLEETOP 0x006927e0
bool tSurface::fn_006927e0( int x, int y, int color, int font, const unsigned short *text, const tRect *area )
{
	void *pixels = field_60;
	if ( !pixels )
		return false;
	tGLRectI clip;
	if ( area )
	{
		fn_006927e0_Set( clip, area->left, area->top, area->right, area->bottom );
		fn_006927e0_Clip( clip, field_64.left, field_64.top, field_64.right, field_64.bottom );
	}
	else
		fn_006927e0_Set( clip, field_64.left, field_64.top, field_64.right, field_64.bottom );
	if ( fn_006927e0_IsEmpty( clip ) )
		return false;
	tUniFont uniFont( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	uniFont.mSetFontID( fn_00692e40( font ) );
	tFontDraw::mDrawString( 16, field_70, pixels, clip, x, y, color, text, uniFont, 0, 1, -1 );
	return true;
}

// Draws a text inside a rectangle, broken into lines of its width.
// FUNCTION: STARFLEETOP 0x00692950
bool tSurface::fn_00692950( const tRect *rect, int color, int font, const unsigned short *text, const tRect *area )
{
	if ( !field_60 )
		return false;
	tGLRectI clip;
	if ( area )
	{
		fn_006927e0_Set( clip, area->left, area->top, area->right, area->bottom );
		fn_006927e0_Clip( clip, field_64.left, field_64.top, field_64.right, field_64.bottom );
	}
	else
		fn_006927e0_Set( clip, field_64.left, field_64.top, field_64.right, field_64.bottom );
	// The original tests the address of the parameter, not the parameter, so this never runs.
	if ( !&rect )
		( (tRect *)rect )->mSet( field_64.left, field_64.top, field_64.right, field_64.bottom );
	tGLRectI box;
	fn_006927e0_Set( box, rect->left, rect->top, rect->right, rect->bottom );
	fn_006927e0_Clip( clip, box.left, box.top, box.right, box.bottom );
	if ( fn_006927e0_IsEmpty( clip ) )
		return false;
	void *pixels = field_60;
	int x = box.left;
	int y = box.top;
	int width = box.right - box.left;
	width = width >= 0 ? width : 0;
	tUniFont uniFont( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	tFontDraw::eFontDrawFmt format = fn_00692e50( font );
	uniFont.mSetFontID( fn_00692e40( font ) );
	tFontDraw::mDrawString( 16, field_70, pixels, clip, x, y, color, text, uniFont, width, format, &box, 1, -1 );
	return true;
}

// Draws a text inside a rectangle, starting at an offset from its top left corner.
// FUNCTION: STARFLEETOP 0x00692b40
bool tSurface::fn_00692b40( const tRect *rect, int dx, int dy, int color, int font, const unsigned short *text, const tRect *area )
{
	if ( !field_60 )
		return false;
	tGLRectI clip;
	if ( area )
	{
		fn_006927e0_Set( clip, area->left, area->top, area->right, area->bottom );
		fn_006927e0_Clip( clip, field_64.left, field_64.top, field_64.right, field_64.bottom );
	}
	else
		fn_006927e0_Set( clip, field_64.left, field_64.top, field_64.right, field_64.bottom );
	// As in 0x00692950, the original tests the address of the parameter.
	if ( !&rect )
		( (tRect *)rect )->mSet( field_64.left, field_64.top, field_64.right, field_64.bottom );
	tGLRectI box;
	fn_006927e0_Set( box, rect->left, rect->top, rect->right, rect->bottom );
	fn_006927e0_Clip( clip, box.left, box.top, box.right, box.bottom );
	if ( fn_006927e0_IsEmpty( clip ) )
		return false;
	void *pixels = field_60;
	int x = box.left + dx;
	int y = box.top + dy;
	int width = box.right - box.left;
	width = ( width >= 0 ? width : 0 ) - dx;
	tUniFont uniFont( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	tFontDraw::eFontDrawFmt format = fn_00692e50( font );
	uniFont.mSetFontID( fn_00692e40( font ) );
	tFontDraw::mDrawString( 16, field_70, pixels, clip, x, y, color, text, uniFont, width, format, &box, 1, -1 );
	return true;
}

// HYPOTHESIS: the width of a text in a font.
// FUNCTION: STARFLEETOP 0x00692d40
int fn_00692d40( const unsigned short *text, int font )
{
	tUniFont uniFont( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	uniFont.mSetFontID( fn_00692e40( font ) );
	return uniFont.mGetTextWidth( text );
}

// HYPOTHESIS: the height of a text in a font, taken from its first character.
// FUNCTION: STARFLEETOP 0x00692dc0
int fn_00692dc0( const unsigned short *text, int font )
{
	tUniFont uniFont( (eTypeface)1, (eFontStyle)1, (ePointSize)12 );
	unsigned short c = *text;
	uniFont.mSetFontID( fn_00692e40( font ) );
	return uniFont.mGetFontHeight( c );
}

// HYPOTHESIS: the name of the argument; the body only shows that its top byte is cleared.
// FUNCTION: STARFLEETOP 0x00692e40
unsigned int fn_00692e40( unsigned int value )
{
	return value & 0xffffff;
}

// HYPOTHESIS: how a text is aligned, from the top byte of the same value as the font.
// FUNCTION: STARFLEETOP 0x00692e50
tFontDraw::eFontDrawFmt fn_00692e50( int font )
{
	switch ( font >> 24 )
	{
	case 1:
		return tFontDraw::eLeft;
	case 2:
		return tFontDraw::eCenter;
	case 3:
		return tFontDraw::eRight;
	case 4:
		return tFontDraw::eJustify;
	}
	return tFontDraw::eLeft;
}

#include "unsorted/c_00692f60_Error.h"

// FUNCTION: STARFLEETOP 0x00692f00
c_00692f60_Error::c_00692f60_Error( const char *text, short a )
{
	f_00 = text;
	f_28 = a;
}

// FUNCTION: STARFLEETOP 0x00692f60
c_00692f60_Error::c_00692f60_Error( const tString &text, short a )
{
	f_00 = text;
	f_28 = a;
}

// HYPOTHESIS: the parameter types follow what is passed to it here (body: fn_00693000.cpp).
int fn_00693020( char *a, char *b, int c );

// FUNCTION: STARFLEETOP 0x00692ff0
void fn_00692ff0( tString &a, tString &b, int c )
{
	fn_00693020( a.mOSString(), b.mOSString(), c );
}
