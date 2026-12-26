// Unit:      unsorted/fn_006945C0.cpp
// Functions: 0x006945c0 to 0x00694650, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tFader.h"

// HYPOTHESIS: gives the fader its picture, width by height 16-bit pixels.
// FUNCTION: STARFLEETOP 0x00694650
int tFader::fn_00694650( unsigned short *pixels, int width, int height )
{
	if ( !pixels )
		return 0;
	if ( !field_104 )
		return 2;

	field_84 = width;
	field_88 = height;
	field_8C = width * height;
	field_104 = true;
	fn_00694610();
	field_98 = pixels;
	field_9C = pixels;
	field_40 &= ~8;
	field_A4 = true;
	field_A0 = field_8C;
	field_6C = true;
	return 5;
}
