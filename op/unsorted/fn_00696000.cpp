// Unit:      unsorted/fn_00696000.cpp
// Functions: 0x00696250 to 0x00696db0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#include <string.h>
#define c_00684c00_from_words 1	// MATCH-ONLY: see c_00684c00.h
#include "unsorted/c_00684c00.h"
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

// HYPOTHESIS: where the drawing is in one of the four planes of an image of 32 bits: the plane's next
// byte, whether its run repeats one byte, and what is left of the run.
// MATCH-ONLY: its members and the function below are inline functions for 0x006966e0; written out in its
// loop, the same lines give other registers. The original's names for them are not known.
struct fn_006966e0_Plane
{
	unsigned char *src;
	unsigned char repeat;
	unsigned char count;

	// Reads the byte a run starts with.
	void start()
	{
		unsigned char run = *src;
		repeat = ( run >> 6 ) & 1;
		count = run & 0x3f;
		src++;
	}

	// Goes on by one pixel.
	void step()
	{
		count--;
		if ( !repeat || count == 0 )
			src++;
	}

	unsigned short next()
	{
		if ( count == 0 )
			start();
		unsigned short value = *src;
		step();
		return value;
	}
};

// How many pixels of a run from start to end lie between left and right.
inline int fn_006966e0_Clip( int start, int end, int left, int right, int length )
{
	int count = length;
	if ( end > right )
		count += right - end;
	if ( start < left )
		count += start - left;
	return count;
}

// Draws an image of 32 bits, kept as four planes of runs (red, green, blue, and how much of the pixel
// below shows through). A run of the last plane may be a gap, for which the others hold nothing.
// FUNCTION: STARFLEETOP 0x006966e0
void fn_006966e0( c_tScrollBar_FieldA8 *image, int x, int y, int left, int top, int right, int bottom,
	void *pixels, int pitch, int height, unsigned char flip )
{
	int ( *offsets )[ 4 ] = (int ( * )[ 4 ])image->field_14;
	unsigned char *data = (unsigned char *)( offsets + image->field_02 );
	int row = top;
	int stride = ( (unsigned int)pitch >> 1 ) - right + left;
	if ( flip )
	{
		row = height - top - 1;
		stride = -stride;
	}

	unsigned short *dst = (unsigned short *)( (char *)pixels + row * pitch ) + left;
	fn_006966e0_Plane planes[ 4 ];

	for ( int j = top; j < bottom; j++ )
	{
		for ( int k = 0; k < 4; k++ )
		{
			planes[ k ].src = data + offsets[ j - y ][ k ];
			planes[ k ].count = 0;
		}

		int i = x;
		while ( i < right )
		{
			bool gap = false;
			if ( planes[ 3 ].count == 0 )
			{
				unsigned char run = *planes[ 3 ].src;
				planes[ 3 ].repeat = ( run >> 6 ) & 1;
				planes[ 3 ].count = run & 0x3f;
				if ( run & 0x80 )
				{
					int end = i + planes[ 3 ].count;
					if ( end >= left )
						dst += fn_006966e0_Clip( i, end, left, right, planes[ 3 ].count );
					planes[ 3 ].count = 0;
					i = end;
					gap = true;
				}
				planes[ 3 ].src++;
				if ( gap )
					continue;
			}

			unsigned short red = planes[ 0 ].next();
			unsigned short green = planes[ 1 ].next();
			unsigned short blue = planes[ 2 ].next();

			if ( i++ >= left )
			{
				unsigned char rest = *planes[ 3 ].src;
				*dst = ( ( ( ( ( ( *dst >> 10 ) & 0x1f ) * rest >> 8 ) + red ) << 5 )
					+ green + ( ( ( *dst >> 5 ) & 0x1f ) * rest >> 8 ) << 5 )
					+ blue + ( ( *dst & 0x1f ) * rest >> 8 );
				dst++;
			}
			planes[ 3 ].step();
		}
		dst += stride;
	}
}

// Copies a rectangle of 16-bit pixels, leaving out those of the value 0xffff when asked. The copy that
// leaves nothing out moves as many bytes as a row has pixels, half of the row, as the original does.
// FUNCTION: STARFLEETOP 0x006969c0
void fn_006969c0( int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k, char l, char m )
{
	int row = f;
	int stride = (unsigned int)j >> 1;
	int width = g - e;
	if ( l )
	{
		row = k - f - 1;
		stride = -stride;
	}

	unsigned short *src = (unsigned short *)b + ( f - d ) * a - c + e;
	unsigned short *dst = (unsigned short *)i + j / 2 * row + e;
	int y;

	if ( m )
	{
		for ( y = f; y < h; y++ )
		{
			for ( int x = 0; x < width; x++ )
			{
				if ( *src != 0xffff )
					*dst = *src;
				dst++;
				src++;
			}
			src += a - width;
			dst += stride - width;
		}
	}
	else
	{
		for ( y = f; y < h; y++ )
		{
			memmove( dst, src, width );
			dst += stride;
			src += a;
		}
	}
}

// Fills a rectangle of 16-bit pixels in a colour.
// FUNCTION: STARFLEETOP 0x00696ab0
void fn_00696ab0( int color, int left, int top, int right, int bottom, void *pixels, int a,
	int height, unsigned char b )
{
	int width = right - left;
	int rows = bottom - top;
	if ( width < 0 || rows < 0 )
		return;

	int row = top;
	int stride = a;
	if ( b )
	{
		row = height - top - 1;
		stride = -stride;
	}

	unsigned short *line = (unsigned short *)( (char *)pixels + row * a ) + left;
	while ( rows-- )
	{
		unsigned short *dst = line;
		for ( int i = 0; i < width; i++ )
			*dst++ = (unsigned short)color;
		line = (unsigned short *)( (char *)line + stride );
	}
}

// HYPOTHESIS: the same test as fn_00696b40 for an image of runs, of 8, 16 and 32 bits.
bool fn_00696c20( c_tScrollBar_FieldA8 *image, int x, int y );
bool fn_00696c80( c_tScrollBar_FieldA8 *image, int x, int y );
bool fn_00696cf0( c_tScrollBar_FieldA8 *image, int x, int y );

// Whether a point hits an image: it lies inside, and the pixel there is not a transparent one.
// FUNCTION: STARFLEETOP 0x00696b40
bool fn_00696b40( c_tObjBase_Field4C *shape, int x, int y )
{
	c_tScrollBar_FieldA8 *image = (c_tScrollBar_FieldA8 *)shape;

	x += image->field_04;
	if ( x < 0 )
		return false;
	if ( x >= image->field_00 )
		return false;
	y += image->field_06;
	if ( y < 0 )
		return false;
	if ( y >= image->field_02 )
		return false;

	switch ( image->field_0e )
	{
	default:
		return false;
	case 2:
		switch ( image->field_0a )
		{
		case 32:
			return fn_00696cf0( image, x, y );
		case 16:
			return fn_00696c80( image, x, y );
		case 8:
			return fn_00696c20( image, x, y );
		}
		break;
	case 1:
		switch ( image->field_0a )
		{
		case 16:
			return ( (unsigned short *)( (char *)image->field_14 + ( image->field_00 << 1 ) * y ) )[ x ] & 0x8000 ? false : true;
		case 8:
			return ( (unsigned char *)image + 0x214 + image->field_00 * y )[ x ] ? true : false;
		}
		break;
	case 0:
		break;
	}
	return true;
}

// Whether the pixel x of line y of an image of 8-bit runs is not in a gap.
// FUNCTION: STARFLEETOP 0x00696c20
bool fn_00696c20( c_tScrollBar_FieldA8 *image, int x, int y )
{
	int *offsets = (int *)( (char *)image + 0x214 );
	unsigned char *src = (unsigned char *)( offsets + image->field_02 ) + offsets[ y ];
	bool result;
	int i = 0;
	while ( i < x )
	{
		i += *src & 0x3f;
		if ( i >= x )
			result = !( *src & 0x80 );
		else
		{
			if ( *src & 0x40 )
			{
				if ( !( *src & 0x80 ) )
					src++;
			}
			else
				src += *src & 0x3f;
			src++;
		}
	}
	return result;
}

// The same for an image of 16-bit runs.
// FUNCTION: STARFLEETOP 0x00696c80
bool fn_00696c80( c_tScrollBar_FieldA8 *image, int x, int y )
{
	int *offsets = (int *)image->field_14;
	unsigned short *src = image->field_14 + image->field_02 * 2 + offsets[ y ];
	bool result;
	int i = 0;
	while ( i < x )
	{
		unsigned short run = *src;
		i += run & 0x3fff;
		if ( i >= x )
			result = !( run & 0x8000 );
		else
		{
			if ( run & 0x4000 )
			{
				if ( !( run & 0x8000 ) )
					src++;
			}
			else
				src += run & 0x3fff;
			src++;
		}
	}
	return result;
}

// The same for an image of 32 bits, by its plane of how much shows through.
// FUNCTION: STARFLEETOP 0x00696cf0
bool fn_00696cf0( c_tScrollBar_FieldA8 *image, int x, int y )
{
	int ( *offsets )[ 4 ] = (int ( * )[ 4 ])image->field_14;
	unsigned char *src = (unsigned char *)( offsets + image->field_02 ) + offsets[ y ][ 3 ];
	bool result;
	int i = 0;
	while ( i < x )
	{
		i += *src & 0x3f;
		if ( i >= x )
			result = !( *src & 0x80 );
		else
		{
			if ( *src & 0x40 )
			{
				if ( !( *src & 0x80 ) )
					src++;
			}
			else
				src += *src & 0x3f;
			src++;
		}
	}
	return result;
}

// MATCH-ONLY: the larger of two values by reference, as an inline function: the line below compares its
// arguments the other way round from the library's _cpp_max. The original's name for it is not known.
inline const int &fn_00696db0_Max( const int &a, const int &b )
{
	return a > b ? a : b;
}

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_00696d70_Type
{
	~g_00696d70_Type() {}
};

// FUNCTION: STARFLEETOP 0x00696d70 _$E4
g_00696d70_Type g_00696d70;

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_00696da0_Type
{
	~g_00696da0_Type() {}
};

// FUNCTION: STARFLEETOP 0x00696da0 _$E9
g_00696da0_Type g_00696da0;

// Draws a line one pixel wide in a colour, clipped to a rectangle.
// Tried without effect on the registers: other forms of the swap, the clamps, the flip of y1, the pixel's
// address and the final loop, else-if for the returns. A variable of its own for the flipped row in all three
// parts gives the original's registers for y1, y2 and x1, but no longer flips in place in ebx, as the original
// does. The upright and level cases as inline functions give other registers again. That variable in one part
// only: upright 95.09% (y2 is then in esi as in the original, y1 in edi, x1 in ebx), level 93.80%, sloping
// 86.01%. A variable of its own for the level case's clamped x1, or y1 *= a before the address in the level
// and sloping cases: no change. The swaps as an inline function by reference, or dx used again for the sloping
// line's width: no change. The clamp as max( left, x1 ) with a < b: 95.05%. The row's own variable set first and
// flipped in place, all three parts: 84.25%; set in the two arms of an if-else: 69.00%.
// HYPOTHESIS: not exact: the same instructions, but the original keeps y1, y2 and x1 in ebx, esi and edi,
// and here they are in esi, edi and ebx; a few instructions beside them change places for it.

// FUNCTION: STARFLEETOP 0x00696db0
void fn_00696db0( int color, int x1, int y1, int x2, int y2, const tRect *clip, void *pixels, int a,
	int height, unsigned char b )
{
	if ( y2 < y1 )
	{
		int swap = x1;
		x1 = x2;
		x2 = swap;
		swap = y1;
		y1 = y2;
		y2 = swap;
	}

	int dx = x2 - x1;
	int dy = y2 - y1;

	if ( dx == 0 )
	{
		if ( x1 < clip->left || x1 >= clip->right )
			return;
		if ( y1 < clip->top )
			y1 = clip->top;
		if ( y2 >= clip->bottom )
			y2 = clip->bottom - 1;
		int count = y2 - y1 + 1;
		if ( count <= 0 )
			return;

		int stride = (unsigned int)a >> 1;
		if ( b )
		{
			y1 = height - y1 - 1;
			stride = -stride;
		}
		unsigned short *dst = (unsigned short *)( (char *)pixels + y1 * a ) + x1;
		while ( count-- )
		{
			*dst = (unsigned short)color;
			dst += stride;
		}
		return;
	}

	if ( dy == 0 )
	{
		if ( y1 < clip->top || y1 >= clip->bottom )
			return;
		if ( x1 > x2 )
		{
			int swap = x1;
			x1 = x2;
			x2 = swap;
		}
		x1 = fn_00696db0_Max( x1, (int)clip->left );
		if ( x2 >= clip->right )
			x2 = clip->right - 1;
		int count = x2 - x1 + 1;
		if ( count <= 0 )
			return;

		if ( b )
			y1 = height - y1 - 1;
		unsigned short *dst = (unsigned short *)( (char *)pixels + y1 * a ) + x1;
		while ( count-- )
			*dst++ = (unsigned short)color;
		return;
	}

	if ( x1 < clip->left )
	{
		if ( x2 < clip->left )
			return;
		y1 += ( clip->left - x1 ) * dy / dx;
		x1 = clip->left;
	}
	else if ( x1 >= clip->right )
	{
		if ( x2 >= clip->right )
			return;
		y1 += ( clip->right - x1 ) * dy / dx;
		x1 = clip->right - 1;
	}
	if ( x2 < clip->left )
	{
		y2 += ( clip->left - x2 ) * dy / dx;
		x2 = clip->left;
	}
	else if ( x2 >= clip->right )
	{
		y2 += ( clip->right - x2 ) * dy / dx;
		x2 = clip->right - 1;
	}

	if ( y2 < clip->top || y1 >= clip->bottom )
		return;
	if ( y1 < clip->top )
	{
		x1 += ( clip->top - y1 ) * dx / dy;
		y1 = clip->top;
		if ( x1 < clip->left )
			x1 = clip->left;
		if ( x1 >= clip->right )
			x1 = clip->right - 1;
	}
	if ( y2 >= clip->bottom )
	{
		x2 += ( clip->bottom - y2 ) * dx / dy;
		y2 = clip->bottom - 1;
		if ( x2 < clip->left )
			x2 = clip->left;
		if ( x2 >= clip->right )
			x2 = clip->right - 1;
	}

	int width = x2 - x1;
	dy = y2 - y1;
	int step;
	if ( width > 0 )
		step = 1;
	else
	{
		step = -1;
		width = -width;
	}

	int length;
	int count;
	if ( dy > width )
	{
		length = dy;
		count = dy + 1;
	}
	else
	{
		length = width;
		count = width + 1;
	}
	int stride = (unsigned int)a >> 1;
	int errorX = length >> 1;
	int errorY = errorX;
	if ( b )
	{
		y1 = height - y1 - 1;
		stride = -stride;
	}
	unsigned short *dst = (unsigned short *)( (char *)pixels + y1 * a ) + x1;
	while ( count-- > 0 )
	{
		*dst = (unsigned short)color;
		errorX += width;
		if ( errorX > length )
		{
			errorX -= length;
			dst += step;
		}
		errorY += dy;
		if ( errorY > length )
		{
			errorY -= length;
			dst += stride;
		}
	}
}

// HYPOTHESIS: a global with an empty destructor and no constructor; the original code shows
// only its exit registration, so neither its class nor its name is known.
struct g_006970f0_Type
{
	~g_006970f0_Type() {}
};

// FUNCTION: STARFLEETOP 0x006970f0 _$E14
g_006970f0_Type g_006970f0;

// HYPOTHESIS: the table of words at 0x00883f90; its name is not known.
extern const unsigned int g_00883f90[ 4 ][ 3 ];

// FUNCTION: STARFLEETOP 0x00697110
c_00684c00 g_00c69c98 = &g_00883f90[ 0 ][ 0 ];

// MATCH-ONLY: an inline function keeps the zero from being stored at compile time.
inline unsigned int fn_emit_00697150() { return 0; }
#define fn_emit_00697150_value fn_emit_00697150()	// MATCH-ONLY: the manifest reads no call here

typedef unsigned int UINT;	// as <windows.h> has it; the manifest reads a one-word type only

// HYPOTHESIS: a colour (tTextEdit uses it when set); the expression that gives zero is not known.
// FUNCTION: STARFLEETOP 0x00697150
UINT g_00c69c94 = fn_emit_00697150_value;
