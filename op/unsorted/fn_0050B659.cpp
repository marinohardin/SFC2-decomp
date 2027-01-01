#include "unsorted/tState_Namespace_ScrollText__tScrollText_SFC.h"
#include "unsorted/fn_0050b34a_Line.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tListBox_Base.h"	// fn_005381a3
#include "unsorted/tState_Tactical.h"	// fn_004b7f9e_Rect

extern double g_00c7c150;	// HYPOTHESIS: the game clock

// Draws one line and returns its height. A line's colour starts brighter and fades to its own in the
// first fifth of a second it is drawn.
// FUNCTION: STARFLEETOP 0x0050b678
long tState_Namespace_ScrollText::tScrollText_SFC::fn_0050b678( tGLSurface* surface, long x, long y, void* param_4 )
{
	fn_0050b34a_Line* line = (fn_0050b34a_Line*) param_4;
	if( line->field_18 == 0.0 )
		line->field_18 = g_00c7c150;
	double now = g_00c7c150;
	line->field_28 = now - line->field_18;
	float fade = line->field_28 * 5.0f;
	const tGLPixFmt& format = surface->mGetPixFmt();
	unsigned long color;
	if( fade < 1.0f )
	{
		// The sum's low 16 bits are the integer part: 12582912 is 1.5 * 2^23.
		float sum = ( 1.0f - fade ) * 127.0f + 12582912.0f;
		int add = *(short*) &sum;
		tGLRgbQuad bright;
		bright.field_0x02 = line->field_10[2] + add < 0xff ? line->field_10[2] + add : 0xff;
		bright.field_0x01 = line->field_10[1] + add < 0xff ? line->field_10[1] + add : 0xff;
		bright.field_0x00 = line->field_10[0] + add < 0xff ? line->field_10[0] + add : 0xff;
		bright.field_0x03 = 0xff;
		color = format( bright );
	}
	else
	{
		color = format( *(const tGLRgbQuad*) line->field_10 );
		line->field_14 = color;
	}
	const fn_004b7f9e_Rect& area = *(const fn_004b7f9e_Rect*) &field_0c;
	fn_004b7f9e_Rect clip;
	area.fn_004b99a4( &clip, (const fn_004b7f9e_Rect*) &surface->mGetBounds() );
	int width = area.right - area.left;
	if( width < 0 )
		width = 0;
	fn_005381a3( (int) surface, field_40, width, x, y, color, 0, 4, line->field_08, line->field_04, (RECT*) &clip, 0, 1 );
	return line->field_0c;
}

// Adds a line at the end of the list; the line keeps the text, which is freed when no line is made.
// HYPOTHESIS: 0x005381a3 measures the text here: it gets no surface and fills the rectangle.
// FUNCTION: STARFLEETOP 0x0050b792
void tState_Namespace_ScrollText::tScrollText_SFC::fn_0050b792( long length, unsigned short* text, long param_3 )
{
	if( fn_0050b48d() )
	{
		const fn_004b7f9e_Rect& area = *(const fn_004b7f9e_Rect*) &field_0c;
		fn_004b7f9e_Rect used;
		int width = area.right - area.left;
		if( width < 0 )
			width = 0;
		fn_005381a3( 0, field_40, width, field_0c, field_10, 0, 0, 4, text, length, (RECT*) &area, (int) &used, 0 );
		int extent = used.bottom - used.top;
		int height = ( extent >= 0 ? extent : 0 ) ? ( extent >= 0 ? extent : 0 ) : field_40->vfunction5();
		height += 4 - ( field_40->vfunction5() >> 1 );
		fn_0050b34a_Line* line = new fn_0050b34a_Line( length, text, (const unsigned char*) param_3, height );
		if( !line )
		{
			delete text;
		}
		else
		{
			line->field_00 = 0;
			if( !field_04 )
			{
				field_04 = line;
				line->field_20 = g_00c7c150;
			}
			if( field_08 )
				*(fn_0050b34a_Line**) field_08 = line;
			field_08 = (long) line;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0050b866
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction8( const unsigned short* text, long param_2 )
{
	if( text )
	{
		long length = 0;
		for( const unsigned short* p = text; *p; p++ )
			length++;

		unsigned short* copy = new unsigned short[length + 1];
		if( copy )
		{
			for( long i = 0; i < length; i++ )
				copy[i] = text[i];
			copy[length] = 0;

			fn_0050b792( length, copy, param_2 );
		}
	}
}

// FUNCTION: STARFLEETOP 0x0050b8c9
void tState_Namespace_ScrollText::tScrollText_SFC::vfunction7( const char* text, long param_2 )
{
	if( text )
	{
		long length = 0;
		for( const char* p = text; *p; p++ )
			length++;

		unsigned short* copy = new unsigned short[length + 1];
		if( copy )
		{
			for( long i = 0; i < length; i++ )
				copy[i] = text[i];
			copy[length] = 0;

			fn_0050b792( length, copy, param_2 );
		}
	}
}

extern tState_Namespace_ScrollText::tScrollText_SFC g_00968ff8;
extern tState_Namespace_ScrollText::tScrollText_SFC g_00968fb0;

// MATCH-ONLY: the original stores these two pointers at run time, which a plain pointer given an
// address would not; a value that goes through an inline function does.
inline tScrollText_Base* fn_emit_0050b92e( tScrollText_Base& text )
{
	return &text;
}

// MATCH-ONLY: the initial values are macros because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_0096908c_VALUE fn_emit_0050b92e( g_00968ff8 )
#define g_00969088_VALUE fn_emit_0050b92e( g_00968fb0 )

// HYPOTHESIS: two of the scrolling texts; the exe gives no names.
// FUNCTION: STARFLEETOP 0x0050b92e
tScrollText_Base* g_0096908c = g_0096908c_VALUE;

// FUNCTION: STARFLEETOP 0x0050b93e
tScrollText_Base* g_00969088 = g_00969088_VALUE;
