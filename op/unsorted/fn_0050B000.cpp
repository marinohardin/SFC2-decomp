// Unit:      unsorted/fn_0050B000.cpp
// Functions: 0x0050b2ad to 0x0050b3c8, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)

#include "unsorted/tState_Namespace_ScrollText__tScrollText_SFC.h"

using namespace tState_Namespace_ScrollText;

// The scroll speed, read by tScrollText_SFC's slot 11 (vfunction12).
extern float g_008586d4;

// HYPOTHESIS: two of the scrolling texts, by their slot at +0x2c; the exe gives no names.
extern tScrollText_Base* g_0096908c;
extern tScrollText_Base* g_00969088;

// Sets the scroll speed and has both texts recompute from it.
// FUNCTION: STARFLEETOP 0x0050b2ad
void fn_0050b2ad( float speed )
{
	g_008586d4 = speed;
	g_0096908c->vfunction12();
	g_00969088->vfunction12();
}

// HYPOTHESIS: three global scrolling texts; the exe gives no names, so each carries its address.
// FUNCTION: STARFLEETOP 0x0050b2d6
tState_Namespace_ScrollText::tScrollText_SFC g_00969040;

// FUNCTION: STARFLEETOP 0x0050b300
tState_Namespace_ScrollText::tScrollText_SFC g_00968ff8;

// FUNCTION: STARFLEETOP 0x0050b32a
tState_Namespace_ScrollText::tScrollText_SFC g_00968fb0;

// HYPOTHESIS: one line of a scrolling text (tScrollText_SFC::field_04's list: the next at +0x0,
// the text at +0x8, the height at +0xc, times at +0x18 and +0x20). No vtable, no name in the exe.
struct fn_0050b34a_Line
{
	fn_0050b34a_Line( long length, unsigned short* text, const unsigned char* colour, long height );

	fn_0050b34a_Line*	field_00;
	long			field_04;
	unsigned short*		field_08;
	long			field_0c;
	// HYPOTHESIS: four colour bytes.
	unsigned char		field_10[4];
	long			field_14;
	double			field_18;
	double			field_20;
	float			field_28;
};

// FUNCTION: STARFLEETOP 0x0050b34a
fn_0050b34a_Line::fn_0050b34a_Line( long length, unsigned short* text, const unsigned char* colour, long height )
{
	field_00 = 0;
	field_04 = length;
	field_08 = text;
	field_0c = height;
	field_14 = 0;
	field_18 = 0.0;
	field_20 = 0.0;
	field_28 = 0.0f;
	if (!colour)
	{
		field_10[3] = 0xaf;
		field_10[0] = 0xaf;
		field_10[1] = 0xaf;
		field_10[2] = 0xaf;
	}
	else
	{
		*(long*)field_10 = *(const long*)colour;
	}
}

// FUNCTION: STARFLEETOP 0x0050b399
tState_Namespace_ScrollText::tScrollText_SFC::tScrollText_SFC()
{
	field_04 = 0;
	field_08 = 0;
	field_0c = 0;
	field_10 = 0;
	field_14 = 0;
	field_18 = 0;
	// MATCH-ONLY: a store the compiler cannot place keeps the double's store after it, as in
	// the original; a plain assignment lets the double's store move up to the vtable. The
	// original may have cleared +0x40 through a member's inline function.
	tBitmapFontEx** p = &field_40;
	*p = 0;
	field_20 = 0.0;
	field_3c = false;
	field_28 = 0.75f;
}
