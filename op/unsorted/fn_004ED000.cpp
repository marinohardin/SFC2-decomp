#include "unsorted/fn_008cc620_object.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

extern char g_0092f7b0;
extern long g_008577b8;

float fn_005050e2( float value );
void fn_004bd431();

// HYPOTHESIS: the exit registration VC6 writes for a global object with an empty destructor
// (the lone `ret` at 0x004bd431). Written as a function: the object's empty initializer has no
// address of its own, so the definition cannot carry the claim.
// FUNCTION: STARFLEETOP 0x004ed369
void fn_004ed369()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a global matrix at 0x0092f668; its name is not known.
// FUNCTION: STARFLEETOP 0x004ed37a
tMatrix g_0092f668;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_0092f6b0_VALUE { { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 191.0f ), fn_005050e2( 31.0f ), fn_005050e2( 160.0f ) }, \
	{ fn_005050e2( 32.0f ), fn_005050e2( 191.0f ), fn_005050e2( 63.0f ), fn_005050e2( 160.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 191.0f ), fn_005050e2( 95.0f ), fn_005050e2( 160.0f ) }, \
	{ fn_005050e2( 96.0f ), fn_005050e2( 191.0f ), fn_005050e2( 127.0f ), fn_005050e2( 160.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 191.0f ), fn_005050e2( 159.0f ), fn_005050e2( 160.0f ) }, \
	{ fn_005050e2( 160.0f ), fn_005050e2( 191.0f ), fn_005050e2( 191.0f ), fn_005050e2( 160.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 191.0f ), fn_005050e2( 223.0f ), fn_005050e2( 160.0f ) }, \
	{ fn_005050e2( 224.0f ), fn_005050e2( 191.0f ), fn_005050e2( 255.0f ), fn_005050e2( 160.0f ) } }, { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 159.0f ), fn_005050e2( 31.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 32.0f ), fn_005050e2( 159.0f ), fn_005050e2( 63.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 159.0f ), fn_005050e2( 95.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 96.0f ), fn_005050e2( 159.0f ), fn_005050e2( 127.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 159.0f ), fn_005050e2( 159.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 160.0f ), fn_005050e2( 159.0f ), fn_005050e2( 191.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 159.0f ), fn_005050e2( 223.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 224.0f ), fn_005050e2( 159.0f ), fn_005050e2( 255.0f ), fn_005050e2( 128.0f ) } } }
// HYPOTHESIS: the corpses' texture coordinates (left, top, right, bottom) for each of 8 frames, in
// two rows of cells of 32 pixels; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x004ed391
float g_0092f6b0[2][8][4] = g_0092f6b0_VALUE;

// FUNCTION: STARFLEETOP 0x004ed88c
void fn_004ed88c()
{
	if (!g_0092f7b0)
	{
		g_008577b8 = g_008cc620->vfunction2( "assets/textures/Klingon-Splat.bmp", 1, 0, 0 );
	}
	g_0092f7b0 = 1;
}
