// Unit:      unsorted/fn_00696000.cpp
// Functions: 0x00696250 to 0x00696db0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include "unsorted/tScrollBar.h"	// c_tScrollBar_FieldA8

extern unsigned int g_00c69854[ 256 ];

void fn_00695e10( unsigned int color );

// Draws an 8-bit image in one colour: each pixel says how far the colour is darkened. Both kinds of
// image are drawn the same way, so pixel 0 is not left out here as it is in fn_00695d00.
// FUNCTION: STARFLEETOP 0x00696250
void fn_00696250( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip, int c )
{
	fn_00695e10( c );

	int row = top;
	int stride = (unsigned int)pitch >> 1;
	if ( flip )
	{
		row = height - top - 1;
		stride = -stride;
	}

	int imageWidth = image->field_00;
	unsigned char *src = (unsigned char *)image + 0x214 + ( top - y ) * imageWidth - x + left;
	unsigned short *dst = (unsigned short *)( (char *)pixels + row * pitch ) + left;
	int i, j;

	int width = right - left;
	stride -= width;
	imageWidth -= width;
	switch ( image->field_0e )
	{
	case 1:
		for ( j = top; j < bottom; j++ )
		{
			i = width;
			while ( i-- )
				*dst++ = (unsigned short)g_00c69854[ *src++ ];
			dst += stride;
			src += imageWidth;
		}
		break;
	case 0:
		for ( j = top; j < bottom; j++ )
		{
			i = width;
			while ( i-- )
				*dst++ = (unsigned short)g_00c69854[ *src++ ];
			dst += stride;
			src += imageWidth;
		}
		break;
	}
}
