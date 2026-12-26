#include "unsorted/tBitmapFontEx.h"

// FUNCTION: STARFLEETOP 0x0053805e
void tBitmapFontEx::vfunction10()
{
	field_20++;
}

void __fastcall fn_00537bfd(int* self);

// FUNCTION: STARFLEETOP 0x00538062
void tBitmapFontEx::vfunction11()
{
	if (field_20 != 0) {
		field_20--;
		if (field_20 == 0) {
			fn_00537bfd((int*)this);
			delete this;
		}
	} else {
		field_20 = 0;
	}
}

// FUNCTION: STARFLEETOP 0x00538093
void tBitmapFontEx::vfunction12()
{
	vfunction11();
}

tBitmapFontEx *fn_005380dd();
extern "C" int __cdecl stricmp( const char *a, const char *b );
extern char g_00c3224c[];

// HYPOTHESIS: walks the fonts from the first one (0x005380dd) through slot 9 (the next) for the
// one whose name, copied by slot 4, matches.
// FUNCTION: STARFLEETOP 0x00538098
tBitmapFontEx *fn_00538098( const char *name )
{
	tBitmapFontEx *font = fn_005380dd();
	while ( font != 0 ) {
		font->vfunction4( g_00c3224c, 0x100 );
		if ( stricmp( g_00c3224c, name ) == 0 )
			return font;
		font = (tBitmapFontEx *)font->vfunction9();
	}
	return 0;
}

void __fastcall fn_00537bd8( int* self );
void fn_007364c0( char *to, const char *from );
void fn_007364d0( char *to, const char *from );

extern int g_00c3244c;	// the head of the list of fonts

// FUNCTION: STARFLEETOP 0x005380dd
tBitmapFontEx *fn_005380dd()
{
	return (tBitmapFontEx *)g_00c3244c;
}

// Finds the font of this name, or loads it and links it to the others; the caller gets a reference.
// HYPOTHESIS: the extension (g_0085af60) is read off the game's font files, not off the exe's bytes.
// FUNCTION: STARFLEETOP 0x005380e3
tBitmapFontEx *fn_005380e3( const char *name )
{
	tBitmapFontEx *font = fn_00538098( name );
	if ( font == 0 ) {
		font = new tBitmapFontEx;
		if ( font != 0 ) {
			char path[0x104];
			fn_007364c0( path, "assets\\aafonts\\" );
			fn_007364d0( path, name );
			fn_007364d0( path, ".bft" );
			if ( !font->vfunction7( path ) ) {
				delete font;
				font = 0;
			}
			else
				fn_00537bd8( (int*)font );
		}
	}
	if ( font != 0 )
		font->vfunction10();
	return font;
}

// FUNCTION: STARFLEETOP 0x0053860e
char fn_0053860e( int c )
{
	return "; !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~"[( c - 0x20U & 0xff ) + 1];
}

extern unsigned char g_00c32458[0x40][0x100];
extern unsigned char g_00c36458[0x20][0x100];
extern char g_00c38459;
extern float g_007b06e4;
extern float g_007959c8;

void fn_005387ee();

// Draws an 8-bit coverage bitmap in one colour on a 5-5-5 surface, clipped to a rectangle
// (left, top, right, bottom); the tables hold level * coverage / 255.
// FUNCTION: STARFLEETOP 0x00538621
void fn_00538621( const int *clip, unsigned int color, int x, int y, int pitch, unsigned char *dest, int width, int height, const unsigned char *src )
{
	if ( src == 0 || dest == 0 )
		return;
	if ( x > clip[2] || x + width <= clip[0] || y > clip[3] || y + height <= clip[1] )
		return;

	int cols = width;
	if ( x + width > clip[2] )
		cols = clip[2] - x;
	int skipX = 0;
	if ( x < clip[0] ) {
		skipX = clip[0] - x;
		cols -= skipX;
	}
	int rows = height;
	if ( y + height > clip[3] )
		rows = clip[3] - y;
	int skipY = 0;
	if ( y < clip[1] ) {
		skipY = clip[1] - y;
		rows -= skipY;
	}

	unsigned char *destRow = dest + skipY * pitch + skipX * 2;
	const unsigned char *srcRow = src + skipY * width + skipX;
	fn_005387ee();

	const unsigned char *red = g_00c36458[( color >> 10 ) & 0x1f];
	const unsigned char *green = g_00c36458[( color >> 5 ) & 0x1f];
	const unsigned char *blue = g_00c36458[color & 0x1f];

	while ( rows-- ) {
		const unsigned char *from = srcRow;
		unsigned short *to = (unsigned short *)destRow;
		for ( int i = 0; i < cols; i++ ) {
			unsigned int a = *from;
			if ( a != 0 ) {
				if ( a != 0xff ) {
					unsigned int d = *to;
					*to = ( ( g_00c36458[( d >> 10 ) & 0x1f][0xff - a] + red[a] ) << 10 )
						| ( ( g_00c36458[( d >> 5 ) & 0x1f][0xff - a] + green[a] ) << 5 )
						| ( g_00c36458[d & 0x1f][0xff - a] + blue[a] );
				}
				else
					*to = (unsigned short)color;
			}
			to++;
			from++;
		}
		destRow += pitch;
		srcRow += width;
	}
}

// FUNCTION: STARFLEETOP 0x005387ee
void fn_005387ee()
{
	if ( g_00c38459 == 0 ) {
		int row;
		unsigned int col;
		for ( row = 0; row < 0x20; row++ )
			for ( col = 0; col < 0x100; col++ )
				g_00c36458[row][col] = (unsigned char)( (float)row * (float)(int)col * g_007b06e4 + g_007959c8 );
		for ( row = 0; row < 0x40; row++ )
			for ( col = 0; col < 0x100; col++ )
				g_00c32458[row][col] = (unsigned char)( (float)row * (float)(int)col * g_007b06e4 + g_007959c8 );
		g_00c38459 = 1;
	}
}

// The same for a 5-6-5 surface.
// FUNCTION: STARFLEETOP 0x00538897
void fn_00538897( const int *clip, unsigned int color, int x, int y, int pitch, unsigned char *dest, int width, int height, const unsigned char *src )
{
	if ( src == 0 || dest == 0 )
		return;
	if ( x > clip[2] || x + width <= clip[0] || y > clip[3] || y + height <= clip[1] )
		return;

	int cols = width;
	if ( x + width > clip[2] )
		cols = clip[2] - x;
	int skipX = 0;
	if ( x < clip[0] ) {
		skipX = clip[0] - x;
		cols -= skipX;
	}
	int rows = height;
	if ( y + height > clip[3] )
		rows = clip[3] - y;
	int skipY = 0;
	if ( y < clip[1] ) {
		skipY = clip[1] - y;
		rows -= skipY;
	}

	unsigned char *destRow = dest + skipY * pitch + skipX * 2;
	const unsigned char *srcRow = src + skipY * width + skipX;
	fn_005387ee();

	const unsigned char *red = g_00c36458[( color >> 11 ) & 0x1f];
	const unsigned char *green = g_00c32458[( color >> 5 ) & 0x3f];
	const unsigned char *blue = g_00c36458[color & 0x1f];

	while ( rows-- ) {
		const unsigned char *from = srcRow;
		unsigned short *to = (unsigned short *)destRow;
		for ( int i = 0; i < cols; i++ ) {
			unsigned int a = *from;
			if ( a != 0 ) {
				if ( a != 0xff ) {
					unsigned int d = *to;
					*to = ( ( g_00c36458[( d >> 11 ) & 0x1f][0xff - a] + red[a] ) << 11 )
						| ( ( g_00c32458[( d >> 5 ) & 0x3f][0xff - a] + green[a] ) << 5 )
						| ( g_00c36458[d & 0x1f][0xff - a] + blue[a] );
				}
				else
					*to = (unsigned short)color;
			}
			to++;
			from++;
		}
		destRow += pitch;
		srcRow += width;
	}
}

extern char g_00c38458;		// "ASCIICharacterSet"
long __fastcall fn_005e8efa( void* self );

// Finds how much of a text fits in a width: up to a line feed, or to the last break character before
// the width runs out, or to the character that no longer fits. Gives the number of characters, their
// width and where the next line starts (0 at the end of the text).
// MATCH-ONLY: the cast passes the character in 16 bits, as the original does; 0x0053860e is claimed
// with an int parameter.
// FUNCTION: STARFLEETOP 0x00538a69
void fn_00538a69( tBitmapFontEx *font, unsigned short *text, int length, int maxWidth, unsigned short breakChar, int *outCount, int *outWidth, unsigned short **outNext )
{
	int width = 0;
	int i = 0;
	int breakWidth;
	int breakCount = 0;
	unsigned short *breakNext = 0;
	unsigned short *next = text;
	for ( ; i < length; i++ ) {
		unsigned short c = *next;
		if ( c == 10 ) {
			next++;
			*outWidth = width;
			*outCount = i;
			*outNext = next;
			return;
		}
		void *glyph;
		if ( g_00c38458 )
			glyph = font->vfunction1( (unsigned char)( (char (*)( unsigned short ))fn_0053860e )( c ) );
		else
			glyph = font->vfunction1( c );
		if ( glyph != 0 ) {
			int glyphWidth = fn_005e8efa( glyph );
			if ( c == breakChar ) {
				breakWidth = width;
				breakCount = i;
				breakNext = next + 1;
			}
			if ( width + glyphWidth > maxWidth ) {
				if ( breakNext != 0 ) {
					*outWidth = breakWidth;
					*outCount = breakCount;
					*outNext = breakNext;
				}
				else {
					*outWidth = width;
					*outCount = i;
					*outNext = next;
				}
				return;
			}
			width += glyphWidth;
		}
		next++;
	}
	*outWidth = width;
	*outCount = i;
	*outNext = 0;
}
