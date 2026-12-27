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

// Draws an 8-bit image of runs in one colour, blended by the image's opacity (field_0c, 0 to 255): each
// pixel says how far the colour is darkened. The runs are those of fn_00695970, but a gap is filled with
// the full colour here, where fn_00695ed0 leaves it out.
// FUNCTION: STARFLEETOP 0x00696350
void fn_00696350( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip, int c )
{
	fn_00695e10( c );

	int *offsets = (int *)( (char *)image + 0x214 );
	unsigned char *data = (unsigned char *)( offsets + image->field_02 );
	int row = top;
	int stride = ( (unsigned int)pitch >> 1 ) - right + left;
	if ( flip )
	{
		row = height - top - 1;
		stride = -stride;
	}

	unsigned char *src;
	unsigned short *dst = (unsigned short *)( (char *)pixels + row * pitch ) + left;

	for ( int j = top; j < bottom; j++ )
	{
		src = data + offsets[ j - y ];
		int count;
		for ( int i = x; i < right; i += count )
		{
			int repeat = *src & 0x40;
			int gap = *src & 0x80;
			count = *src & 0x3f;
			src++;
			int end = i + count;
			if ( end >= left )
			{
				int start;
				int n;
				if ( i < left )
				{
					start = left - i;
					if ( !repeat )
						src += start;
				}
				else
					start = 0;
				if ( i + count > right )
					count = right - i;

				if ( gap )
				{
					for ( n = start; n < count; n++ )
						*dst++ = (unsigned short)g_00c69854[ 0 ];
				}
				else if ( image->field_0c == 0 )
					dst += count - start;
				else
				{
					if ( repeat )
					{
						if ( image->field_0c == 255 )
						{
							for ( n = start; n < count; n++ )
								*dst++ = (unsigned short)g_00c69854[ *src ];
						}
						else
						{
							unsigned int color = g_00c69854[ *src ];
							int red = ( ( color >> 10 ) & 0x1f ) * image->field_0c >> 8;
							int green = ( ( color >> 5 ) & 0x1f ) * image->field_0c >> 8;
							int blue = ( color & 0x1f ) * image->field_0c >> 8;
							unsigned short rest = 255 - image->field_0c;
							for ( n = start; n < count; n++ )
							{
								*dst = ( ( ( ( *dst >> 10 ) & 0x1f ) * rest >> 8 ) + red ) << 10
									| ( ( ( ( *dst >> 5 ) & 0x1f ) * rest >> 8 ) + green ) << 5
									| ( ( ( *dst & 0x1f ) * rest >> 8 ) + blue );
								dst++;
							}
						}
						src++;
					}
					else if ( image->field_0c == 255 )
					{
						for ( n = start; n < count; n++ )
							*dst++ = (unsigned short)g_00c69854[ *src++ ];
					}
					else
					{
						for ( n = start; n < count; n++ )
						{
							unsigned short rest = 255 - image->field_0c;
							int red = ( ( g_00c69854[ *src ] >> 10 ) & 0x1f ) * image->field_0c >> 8;
							int green = ( ( g_00c69854[ *src ] >> 5 ) & 0x1f ) * image->field_0c >> 8;
							int blue = ( g_00c69854[ *src ] & 0x1f ) * image->field_0c >> 8;
							*dst = ( ( ( ( *dst >> 10 ) & 0x1f ) * rest >> 8 ) + red ) << 10
								| ( ( ( ( *dst >> 5 ) & 0x1f ) * rest >> 8 ) + green ) << 5
								| ( ( ( *dst & 0x1f ) * rest >> 8 ) + blue );
							src++;
							dst++;
						}
					}
				}
			}
			else if ( !repeat )
				src += count;
			else if ( !gap )
				src++;
		}
		dst += stride;
	}
}
