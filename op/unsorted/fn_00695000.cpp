#include <windows.h>
#include <string.h>
#include "unsorted/tScrollBar.h"	// c_tScrollBar_FieldA8

void *fn_00695150( int zero, int size );

// HYPOTHESIS: the first value asks for zeroed memory.
// FUNCTION: STARFLEETOP 0x00695120
void *fn_00695120( int zero, int size )
{
	return fn_00695150( zero, size );
}

int fn_00695180( void *p ) throw();

// FUNCTION: STARFLEETOP 0x00695140
int fn_00695140( void *p )
{
	return fn_00695180( p );
}

// HYPOTHESIS: only the low byte of the first value is tested, so it was probably a truth value.
// FUNCTION: STARFLEETOP 0x00695150
void *fn_00695150( int zero, int size )
{
	return GlobalLock( GlobalAlloc( ( (char)zero ? GMEM_ZEROINIT : 0 ) + GMEM_MOVEABLE | GMEM_DDESHARE, size ) );
}

// FUNCTION: STARFLEETOP 0x00695180
int fn_00695180( void *p ) throw()
{
	HGLOBAL handle = GlobalHandle( p );
	GlobalUnlock( handle );
	return GlobalFree( handle ) == NULL;
}

// HYPOTHESIS: the functions 0x006951e0 chooses from, by the image's kind and depth; they take its values.
void fn_00695400( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip );
void fn_00695510( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip );
void fn_00695860( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip );
void fn_00695970( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip );
void fn_00695d00( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip, int c );
void fn_00695ed0( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip, int c );
void fn_00696250( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip, int c );
void fn_00696350( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip, int c );
void fn_006966e0( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip );

// HYPOTHESIS: copies the part of an image inside a rectangle to pixels; only the low byte of the
// last value is tested, so it was probably a truth value.
// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_006951d0_Type
{
	~g_006951d0_Type() {}
};

// FUNCTION: STARFLEETOP 0x006951d0 _$E4
g_006951d0_Type g_006951d0;

// FUNCTION: STARFLEETOP 0x006951e0
void fn_006951e0( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip, int c, int d )
{
	if ( image->field_0e == 2 )
	{
		switch ( image->field_0a )
		{
		case 32:
			fn_006966e0( image, x, y, left, top, right, bottom, pixels, pitch, height, flip );
			break;
		case 16:
			fn_00695510( image, x, y, left, top, right, bottom, pixels, pitch, height, flip );
			break;
		case 8:
			if ( c )
			{
				if ( (char)d )
					fn_00695ed0( image, x, y, left, top, right, bottom, pixels, pitch, height, flip, c );
				else
					fn_00696350( image, x, y, left, top, right, bottom, pixels, pitch, height, flip, c );
			}
			else
				fn_00695970( image, x, y, left, top, right, bottom, pixels, pitch, height, flip );
			break;
		}
	}
	else if ( image->field_0a == 8 )
	{
		if ( c )
		{
			if ( (char)d )
				fn_00695d00( image, x, y, left, top, right, bottom, pixels, pitch, height, flip, c );
			else
				fn_00696250( image, x, y, left, top, right, bottom, pixels, pitch, height, flip, c );
		}
		else
			fn_00695860( image, x, y, left, top, right, bottom, pixels, pitch, height, flip );
	}
	else if ( image->field_0a == 16 )
		fn_00695400( image, x, y, left, top, right, bottom, pixels, pitch, height, flip );
}

// Draws a 16-bit image; the pitch is in bytes, and the last value asks for the rows from the bottom up.
// HYPOTHESIS: not exact (97.9%): the original doubles the width (shl ebp, 1) before the memmove loop's
// first test, and this doubles it after. Tried: right <<= 1 before the loop spills the width; a width
// of its own (or in another variable) puts the shl right but swaps ebx and ebp; a size local gives lea.
// A width worked out in each case gives case 0 exactly, but case 1 then has its width in edx, not ebp.
// FUNCTION: STARFLEETOP 0x00695400
void fn_00695400( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip )
{
	int row = top;
	int stride = (unsigned int)pitch >> 1;
	if ( flip )
	{
		row = height - top - 1;
		stride = -stride;
	}

	int imageWidth = image->field_00;
	unsigned short *src = (unsigned short *)( (char *)image->field_14 + ( top - y ) * ( imageWidth << 1 ) ) + ( left - x );
	unsigned short *dst = (unsigned short *)( (char *)pixels + row * pitch ) + left;
	int i, j;

	right -= left;	// from here on the width
	switch ( image->field_0e )
	{
	case 1:
		stride -= right;
		imageWidth -= right;
		for ( j = top; j < bottom; j++ )
		{
			i = right;
			while ( i-- )
			{
				if ( !( *src & 0x8000 ) )
					*dst = *src;
				dst++;
				src++;
			}
			dst += stride;
			src += imageWidth;
		}
		break;
	case 0:
		for ( j = top; j < bottom; j++ )
		{
			memmove( dst, src, right * 2 );
			dst += stride;
			src += imageWidth;
		}
		break;
	}
}

// Draws a 16-bit image of runs, blended by the image's opacity (field_0c, 0 to 255). The rows' offsets
// come first, then the runs: a count, with 0x4000 for one repeated pixel and 0x8000 for a gap.
// HYPOTHESIS: not exact (99.3%): in the last loop, which blends a run of different pixels, the original
// stores the pixel and then counts down (dec eax), and this does the reverse. The rest is the same.
// The other share must be an int that holds an unsigned short: as an unsigned short it is widened in
// each term, and the old pixel is then worked out first. With dst++ after the store (or *dst++ = ) the
// store comes first as in the original, but left is reloaded at the end of the runs' loop, not at its
// start (98.5%); src declared before dst, i + count > right and the memcpy's forms do not change that.
// Also no better: src++ inside the last term, in the for's step or before dst++; dst++ after rest; the
// old position in a local of its own (90.5%).
// FUNCTION: STARFLEETOP 0x00695510
void fn_00695510( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip )
{
	int *offsets = (int *)image->field_14;
	unsigned short *data = (unsigned short *)( offsets + image->field_02 );
	int row = top;
	int stride = ( (unsigned int)pitch >> 1 ) - right + left;
	if ( flip )
	{
		row = height - top - 1;
		stride = -stride;
	}

	unsigned short *dst = (unsigned short *)( (char *)pixels + row * pitch ) + left;

	for ( int j = top; j < bottom; j++ )
	{
		unsigned short *src = data + offsets[ j - y ];
		int count;
		for ( int i = x; i < right; i += count )
		{
			int repeat = *src & 0x4000;
			int gap = *src & 0x8000;
			count = *src & 0x3fff;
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
				if ( end > right )
					count = right - i;

				if ( !gap && image->field_0c )
				{
					if ( repeat )
					{
						if ( image->field_0c == 255 )
						{
							for ( n = start; n < count; n++ )
								*dst++ = *src;
						}
						else
						{
							int red = ( ( *src >> 10 ) & 0x1f ) * image->field_0c >> 8;
							int green = ( ( *src >> 5 ) & 0x1f ) * image->field_0c >> 8;
							int blue = ( *src & 0x1f ) * image->field_0c >> 8;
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
						n = count - start;
						memcpy( dst, src, n * 2 );
						dst += n;
						src += n;
					}
					else
					{
						for ( n = start; n < count; n++ )
						{
							dst++;
							short alpha = image->field_0c;
							int rest = (unsigned short)( 255 - alpha );
							dst[ -1 ] = ( ( ( ( *src >> 10 ) & 0x1f ) * alpha >> 8 ) + ( ( ( dst[ -1 ] >> 10 ) & 0x1f ) * rest >> 8 ) ) << 10
								| ( ( ( ( *src >> 5 ) & 0x1f ) * alpha >> 8 ) + ( ( ( dst[ -1 ] >> 5 ) & 0x1f ) * rest >> 8 ) ) << 5
								| ( ( ( *src & 0x1f ) * alpha >> 8 ) + ( ( dst[ -1 ] & 0x1f ) * rest >> 8 ) );
							src++;
						}
					}
				}
				else
					dst += count - start;
			}
			else if ( !repeat )
				src += count;
			else if ( !gap )
				src++;
		}
		dst += stride;
	}
}

// Draws an 8-bit image through its palette of 16-bit colours, which comes before the pixels.
// FUNCTION: STARFLEETOP 0x00695860
void fn_00695860( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip )
{
	int row = top;
	int stride = (unsigned int)pitch >> 1;
	if ( flip )
	{
		row = height - top - 1;
		stride = -stride;
	}

	int imageWidth = image->field_00;
	unsigned short *palette = image->field_14;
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
			{
				if ( *src )
					*dst = palette[ *src ];
				dst++;
				src++;
			}
			dst += stride;
			src += imageWidth;
		}
		break;
	case 0:
		for ( j = top; j < bottom; j++ )
		{
			i = width;
			while ( i-- )
				*dst++= palette[ *src++ ];
			dst += stride;
			src += imageWidth;
		}
		break;
	}
}

// Draws an 8-bit image of runs through its palette, blended by the image's opacity (field_0c, 0 to 255).
// The rows' offsets come after the palette, then the runs: a count, with 0x40 for one repeated pixel and
// 0x80 for a gap.
// HYPOTHESIS: not exact (99.5%): in the last loop, which blends a run of different pixels, the original
// works out the palette colour's share before the old pixel's, and this does the reverse, so eax and
// ecx, and esi and edi, change places there. The rest of the function is the same.
// Tried, no better: src++ before dst++, the sums' operands swapped, the colour in a local in either branch.
// In the last loop, rest as an int that holds an unsigned short gives the original's order there, but
// moves dst from edx to esi in the whole function (96.7%, with either order of src++ and dst++); that with
// dst++ first and the opacity and the colour in locals gives 92.7%; rest written out in each term, 85.9%;
// the opacity in a short local with rest an unsigned short changes nothing.
// FUNCTION: STARFLEETOP 0x00695970
void fn_00695970( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip )
{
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

				if ( !gap && image->field_0c )
				{
					if ( repeat )
					{
						if ( image->field_0c == 255 )
						{
							for ( n = start; n < count; n++ )
								*dst++ = image->field_14[ *src ];
						}
						else
						{
							int red = ( ( image->field_14[ *src ] >> 10 ) & 0x1f ) * image->field_0c >> 8;
							int green = ( ( image->field_14[ *src ] >> 5 ) & 0x1f ) * image->field_0c >> 8;
							int blue = ( image->field_14[ *src ] & 0x1f ) * image->field_0c >> 8;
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
							*dst++ = image->field_14[ *src++ ];
					}
					else
					{
						for ( n = start; n < count; n++ )
						{
							unsigned short rest = 255 - image->field_0c;
							int red = ( ( image->field_14[ *src ] >> 10 ) & 0x1f ) * image->field_0c >> 8;
							int green = ( ( image->field_14[ *src ] >> 5 ) & 0x1f ) * image->field_0c >> 8;
							int blue = ( image->field_14[ *src ] & 0x1f ) * image->field_0c >> 8;
							*dst = ( ( ( ( *dst >> 10 ) & 0x1f ) * rest >> 8 ) + red ) << 10
								| ( ( ( ( *dst >> 5 ) & 0x1f ) * rest >> 8 ) + green ) << 5
								| ( ( ( *dst & 0x1f ) * rest >> 8 ) + blue );
							dst++;
							src++;
						}
					}
				}
				else
					dst += count - start;
			}
			else if ( !repeat )
				src += count;
			else if ( !gap )
				src++;
		}
		dst += stride;
	}
}

// One colour in 256 strengths, the full one first, and the colour the table was last made for.
unsigned int g_00c69854[ 256 ];
unsigned int g_00c69c54;

void fn_00695e10( unsigned int color );

// Draws an 8-bit image in one colour: each pixel says how far the colour is darkened.
// FUNCTION: STARFLEETOP 0x00695d00
void fn_00695d00( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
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

	int skip = image->field_00;
	unsigned char *src = (unsigned char *)image + 0x214 + ( top - y ) * skip - x + left;
	unsigned short *dst = (unsigned short *)( (char *)pixels + row * pitch ) + left;
	int i, j;
	unsigned short pixel;

	int width = right - left;
	stride -= width;
	skip -= width;
	switch ( image->field_0e )
	{
	case 1:
		for ( j = top; j < bottom; j++ )
		{
			i = width;
			while ( i-- )
			{
				if ( *src )
				{
					pixel = (unsigned short)g_00c69854[ *src ];
					*dst = pixel;
				}
				dst++;
				src++;
			}
			dst += stride;
			src += skip;
		}
		break;
	case 0:
		for ( j = top; j < bottom; j++ )
		{
			i = width;
			while ( i-- )
			{
				pixel = (unsigned short)g_00c69854[ *src++ ];
				*dst++ = pixel;
			}
			dst += stride;
			src += skip;
		}
		break;
	}
}

// Makes the table of a 15-bit colour's strengths, unless it is the colour the table already holds.
// FUNCTION: STARFLEETOP 0x00695e10
void fn_00695e10( unsigned int color )
{
	if ( g_00c69c54 != color )
	{
		g_00c69c54 = color;
		for ( unsigned int i = 0; i < 256; i++ )
		{
			float strength = ( 255 - i ) / 255.0f;
			g_00c69854[ i ] = ( ( (unsigned int)( ( ( color >> 10 ) & 0x1f ) * strength ) << 5
				| (unsigned int)( ( ( color >> 5 ) & 0x1f ) * strength ) ) << 5 )
				| (unsigned int)( ( color & 0x1f ) * strength );
		}
	}
}

// Draws an 8-bit image of runs in one colour, blended by the image's opacity (field_0c, 0 to 255): each
// pixel says how far the colour is darkened. The runs are those of fn_00695970.
// FUNCTION: STARFLEETOP 0x00695ed0
void fn_00695ed0( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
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

				if ( !gap && image->field_0c )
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
				else
					dst += count - start;
			}
			else if ( !repeat )
				src += count;
			else if ( !gap )
				src++;
		}
		dst += stride;
	}
}
