#include "unsorted/tBitmapFontEx.h"
#include "unsorted/fn_004232aa_List.h"
#include "unsorted/fn_005e89fd_layout.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLSurface.h"
#include "unsorted/tHexPoint.h"
#include "unsorted/tListBox_Base.h"	// fn_005381a3
#include "unsorted/tMetaClientMapPanel.h"	// tMetaClientMapQueue
#include "unsorted/tState_Tactical.h"	// fn_004b7f9e_Rect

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
extern "C" char* __cdecl strcpy( char* aDest, const char* aSource );
extern "C" char* __cdecl strcat( char* aDest, const char* aSource );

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
			strcpy( path, "assets\\aafonts\\" );
			strcat( path, name );
			strcat( path, ".bft" );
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

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// the global itself is not identified.
// FUNCTION: STARFLEETOP 0x00538197
void fn_00538197()
{
	atexit( fn_004bd431 );
}

char fn_0053860e( int c );
void fn_00538621( const int *clip, unsigned int color, int x, int y, int pitch, unsigned char *dest, int width, int height, const unsigned char *src );
void fn_00538897( const int *clip, unsigned int color, int x, int y, int pitch, unsigned char *dest, int width, int height, const unsigned char *src );
void fn_00538a69( tBitmapFontEx *font, unsigned short *text, int length, int maxWidth, unsigned short breakChar, int *outCount, int *outWidth, unsigned short **outNext );
extern char g_00c38458;		// "ASCIICharacterSet"
long __fastcall fn_005e8efa( void* self );

// Draws a text on a surface (a), in lines of a width when the style's bit 0x80 is clear, and gives
// the rectangle it took (c). The style's low bits place each line: 0 left, 1 centred, 2 right,
// 3 justified; b places the text in the clip rectangle: 1 centred, 4 top, 5 bottom, which a text
// that starts with a backslash, v and a letter chooses itself. With d clear it only measures.
// HYPOTHESIS: a glyph record's getters are the shared ones of other classes, hence the casts.
// MATCH-ONLY: the casts of 0x0053860e pass the character in 16 bits, as in 0x00538a69.
// FUNCTION: STARFLEETOP 0x005381a3
void fn_005381a3( int a, tBitmapFontEx *font, int width, int x, int y, int color, int style, int b, unsigned short *text, int length, RECT *clip, int c, int d )
{
	if ( text != 0 && *text == '\\' ) {
		text++;
		char code = (char)*text++;
		int textLength = length - 2;
		int place = b;
		if ( code == 'v' || code == 'V' ) {
			code = (char)*text++;
			textLength--;
			switch ( code ) {
				case 'B':
				case 'b':
					place = 5;
					break;
				case 'C':
				case 'c':
					place = 1;
					break;
				default:
					place = 4;
					break;
			}
		}
		fn_005381a3( a, font, width, x, y, color, style, place, text, textLength, clip, c, d );
		return;
	}

	tGLSurface *surface = (tGLSurface *)a;
	unsigned long bitsPerPixel;
	int pitch;
	unsigned char *bits;
	int formatID;
	if ( (char)d ) {
		if ( surface == 0 || !surface->mLock() )
			return;
		const tGLPixFmt &format = surface->mGetPixFmt();
		bitsPerPixel = format.field_0038;
		pitch = surface->mGetPitch();
		bits = (unsigned char *)surface->mGetBitsPtr();
		formatID = format.field_0034;
		bool known;
		switch ( formatID ) {
			case 2:
			case 3:
				known = true;
				break;
			default:
				known = false;
				break;
		}
		if ( !known ) {
			surface->mUnlock();
			return;
		}
		if ( clip != 0 ) {
			fn_004b7f9e_Rect clipped;
			( (const fn_004b7f9e_Rect *)clip )->fn_004b99a4( &clipped, (const fn_004b7f9e_Rect *)&surface->mGetBounds() );
		}
		else
			clip = (RECT *)&surface->mGetBounds();
	}

	int bytesPerPixel = bitsPerPixel >> 3;
	int height = font->vfunction5();
	int lineBytes = height * pitch;
	int textHeight = font->vfunction5();
	int space = ( (const fn_004b7f9e_Rect *)clip )->bottom - ( (const fn_004b7f9e_Rect *)clip )->top;
	if ( space < 0 )
		space = 0;
	int lineY;
	switch ( b ) {
		case 1:
			lineY = y + ( space - textHeight ) / 2;
			break;
		case 4:
			lineY = y;
			break;
		case 5:
			lineY = y + ( space - textHeight );
			break;
		default:
			lineY = y;
			break;
	}
	unsigned char *destRow = bits + lineY * pitch;
	unsigned short *line = text;
	unsigned short *next = text;
	fn_004b7f9e_Rect used;
	used.left = 0x7fffffff;
	used.top = 0x7fffffff;
	used.right = 0x80000000;
	used.bottom = 0x80000000;
	if ( length < 0 ) {
		length = 0;
		for ( unsigned short *end = text; *end != 0; end++ )
			length++;
	}

	while ( line != 0 ) {
		unsigned short *start = line;
		int spaces = 0;
		int extra;
		int count;
		int lineWidth;
		if ( style & 0x80 ) {
			unsigned short *from = line;
			lineWidth = 0;
			count = 0;
			next = 0;
			for ( ; count < length; count++ ) {
				void *glyph;
				if ( g_00c38458 )
					glyph = font->vfunction1( (unsigned char)( (char (*)( unsigned short ))fn_0053860e )( *from ) );
				else
					glyph = font->vfunction1( *from );
				if ( glyph != 0 )
					lineWidth += fn_005e8efa( glyph );
				from++;
			}
		}
		else
			fn_00538a69( font, line, length, width, ' ', &count, &lineWidth, &next );

		int penX;
		switch ( style & 0x7f ) {
			case 0:
				penX = x;
				break;
			case 1:
				penX = x + ( width - lineWidth ) / 2;
				break;
			case 2:
				penX = x + ( width - lineWidth );
				break;
			case 3:
				penX = x;
				if ( next != 0 ) {
					for ( int j = 0; j < count; j++ )
						if ( line[j] == ' ' )
							spaces++;
					extra = width - lineWidth;
					if ( extra < 0 )
						extra = 0;
				}
				break;
			default:
				penX = x;
				break;
		}

		for ( int i = 0; i < count; i++ ) {
			unsigned short ch = *line++;
			void *glyph;
			if ( g_00c38458 )
				glyph = font->vfunction1( (unsigned char)( (char (*)( unsigned short ))fn_0053860e )( ch ) );
			else
				glyph = font->vfunction1( ch );
			if ( glyph != 0 ) {
				penX += ( (const tHexPoint *)glyph )->fn_005e8f21();
				if ( (char)d ) {
					unsigned char *dest;
					switch ( bytesPerPixel ) {
						case 1:
							dest = destRow + penX;
							break;
						case 2:
							dest = destRow + penX * 2;
							break;
						case 4:
							dest = destRow + penX * 4;
							break;
						default:
							dest = destRow + penX * bytesPerPixel;
							break;
					}
					dest += ( (fn_005e89fd_layout *)glyph )->fn_005e8f25() * pitch;
					switch ( formatID ) {
						case 2:
							fn_00538621( (const int *)clip, color, penX, lineY + ( (fn_005e89fd_layout *)glyph )->fn_005e8f25(), pitch, dest,
								( (tMetaClientMapQueue *)glyph )->fn_005e8efe(), ( (tMetaClientMapQueue *)glyph )->fn_0055f269(),
								(const unsigned char *)( (fn_004232aa_List *)glyph )->fn_00423402() );
							break;
						case 3:
							fn_00538897( (const int *)clip, color, penX, lineY + ( (fn_005e89fd_layout *)glyph )->fn_005e8f25(), pitch, dest,
								( (tMetaClientMapQueue *)glyph )->fn_005e8efe(), ( (tMetaClientMapQueue *)glyph )->fn_0055f269(),
								(const unsigned char *)( (fn_004232aa_List *)glyph )->fn_00423402() );
							break;
					}
				}
				int advance = fn_005e8efa( glyph );
				penX += advance - ( (const tHexPoint *)glyph )->fn_005e8f21();
			}
			if ( spaces != 0 && ch == ' ' ) {
				int add = extra / spaces;
				extra -= add;
				penX += add;
				spaces--;
			}
		}

		if ( lineY < used.top )
			used.top = lineY;
		destRow += lineBytes;
		lineY += height;
		if ( lineY > used.bottom )
			used.bottom = lineY;
		if ( penX < used.left )
			used.left = penX;
		if ( penX + lineWidth > used.right )
			used.right = penX + lineWidth;
		if ( lineY >= ( (const fn_004b7f9e_Rect *)clip )->bottom )
			break;
		if ( next != 0 ) {
			length -= next - start;
			if ( length <= 0 )
				break;
		}
		line = next;
	}

	if ( c != 0 )
		used.fn_004b99a4( (fn_004b7f9e_Rect *)c, (const fn_004b7f9e_Rect *)clip );
	if ( (char)d )
		surface->mUnlock();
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
