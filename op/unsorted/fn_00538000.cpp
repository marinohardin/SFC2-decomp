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
