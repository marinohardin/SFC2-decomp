// Unit:      unsorted/tFader_006945C0.cpp
// Functions: 0x006945c0 to 0x00694650, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <windows.h>
#include <string.h>

#include "unsorted/tFader.h"

// FUNCTION: STARFLEETOP 0x006945c0
void fn_006945c0()
{
	char path[MAX_PATH];
	if ( GetModuleFileName( NULL, path, MAX_PATH - 1 ) )
	{
		char *slash = strrchr( path, '\\' );
		if ( slash )
		{
			*slash = '\0';
			SetCurrentDirectory( path );
		}
	}
}

// FUNCTION: STARFLEETOP 0x00694610
int tFader::dc_UpdateRect()
{
	int y = field_92;
	int x = field_90;
	int bottom = field_88 + y;
	int right = field_84 + x;
	vfunction9( x, y, right, bottom );
	return 5;
}

// HYPOTHESIS: gives the fader its picture, width by height 16-bit pixels.
// FUNCTION: STARFLEETOP 0x00694650
int tFader::dc_SetPicture( unsigned short *pixels, int width, int height )
{
	if ( !pixels )
		return 0;
	if ( !field_104 )
		return 2;

	field_84 = width;
	field_88 = height;
	field_8C = width * height;
	field_104 = true;
	dc_UpdateRect();
	field_98 = pixels;
	field_9C = pixels;
	field_40 &= ~8;
	field_A4 = true;
	field_A0 = field_8C;
	field_6C = true;
	return 5;
}
