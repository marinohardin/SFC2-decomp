#define tvectormath_mult_member
#include "unsorted/tObject_0040ce21.h"
#include "unsorted/tBmpSurf.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tFx_Base.h"
// The class is in unsorted/tFx_Phaser.h; empty lines keep the line numbers.
#include "unsorted/tFx_Phaser.h"








// FUNCTION: STARFLEETOP 0x0050037b
tFx_Phaser *fn_0050037b( tBmpSurf *arg )
{
	static tObject_0040ce21 marker("You'll need more than that");
	return new tFx_Phaser( arg );
}

// The exit destructor of `marker`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x005003da _$E3

float fn_005050e2( float value );

#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();
extern double g_007aa8c8;
extern const double g_007aa448;
extern const double g_007aa450;

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x005003f0
void fn_005003f0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x00500401
tMatrix g_009669a8;

// HYPOTHESIS: a float global; its use is not known.
// FUNCTION: STARFLEETOP 0x00500418
float g_009669a0 = g_007aa448 * g_007aa8c8;

// HYPOTHESIS: a float global; its use is not known.
// FUNCTION: STARFLEETOP 0x00500430
float g_0096699c = g_007aa450 * g_007aa8c8;

// MATCH-ONLY: the initial values here and below are macros because the manifest tool reads a global's
// definition only when its line holds no brace or parenthesis.
#define g_009669f0_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 191.0f ), fn_005050e2( 63.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 191.0f ), fn_005050e2( 127.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 191.0f ), fn_005050e2( 191.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 191.0f ), fn_005050e2( 255.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 127.0f ), fn_005050e2( 63.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 127.0f ), fn_005050e2( 127.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 127.0f ), fn_005050e2( 191.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 127.0f ), fn_005050e2( 255.0f ), fn_005050e2( 64.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 63.0f ), fn_005050e2( 63.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 64.0f ), fn_005050e2( 63.0f ), fn_005050e2( 127.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 63.0f ), fn_005050e2( 191.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 192.0f ), fn_005050e2( 63.0f ), fn_005050e2( 255.0f ), fn_005050e2( 0.0f ) } }
// HYPOTHESIS: texture coordinates (left, top, right, bottom), one set for each of the 12 frames
// tFx_Photon draws; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x00500448
float g_009669f0[12][4] = g_009669f0_VALUE;
















#include "unsorted/fn_008cc620_object.h"










extern char g_00966ac0;
extern long g_00857fc4;



// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_00966ab0_VALUE { fn_005050e2( 64.0f ), fn_005050e2( 255.0f ), fn_005050e2( 127.0f ), fn_005050e2( 192.0f ) }
// HYPOTHESIS: one array of four values; one initializer stores all four.
// FUNCTION: STARFLEETOP 0x005007f4
float g_00966ab0[4] = g_00966ab0_VALUE;

// FUNCTION: STARFLEETOP 0x00500847
void fn_00500847()
{
	if( !g_00966ac0 )
	{
		g_00857fc4 = g_008cc620->vfunction2( "assets/textures/photons-2.bmp", 1, 0, 0 );
		g_00966ac0 = 1;
	}
}

// HYPOTHESIS: no header declares the array element yet; a minimal form so the constructor can be written.
// tFx_Base is in unsorted/tFx_Base.h; empty lines keep the line numbers.













// The element and tFx_Photon are in unsorted/tFx_Photon.h; empty lines keep the line numbers.
#include "unsorted/tFx_Photon.h"













extern float g_007aa8d0;

// FUNCTION: STARFLEETOP 0x00500872
tFx_Photon::tFx_Photon()
{
	field_0e = 1;
	field_10 = g_007aa8d0;
	fn_00500847();
	field_3c = 1;
}

float frand();
extern double g_007aa8c8;
extern float g_0096699c;
extern float g_009669a0;

// FUNCTION: STARFLEETOP 0x005008f4
fn_005008f4_element::fn_005008f4_element()
{
	float a = frand() * 2.0f - 1.0f;
	float b = frand() * 2.0f - 1.0f;
	float c = frand() * 2.0f - 1.0f;
	*(float *)&m00[4] = b;
	*(float *)&m00[8] = a;
	*(float *)&m00[0] = c;
	double t = frand() * g_007aa8c8;
	*(float *)&m00[12] = t + t;
	*(float *)&m00[16] = (g_009669a0 - g_0096699c) * frand() + g_0096699c;
	*(float *)&m00[20] = frand() * 5.0f;
}

void fn_00500b46( tMatrix *, tPoint3, float );
extern float g_0092f61c;
// MATCH-ONLY: the function below names each element of the array above by its own address.
#define g_00966ab0 g_00966ab0[0]
#define g_00966ab4 (&g_00966ab0)[1]
#define g_00966ab8 (&g_00966ab0)[2]
#define g_00966abc (&g_00966ab0)[3]

// HYPOTHESIS: the element draws itself as a quad; its point is at 0 and the floats at 0xc, 0x10, 0x14.
// FUNCTION: STARFLEETOP 0x00500976
void fn_005008f4_element::fn_00500976( tObject_00413ac3_arg *renderer, tPoint3 pos )
{
	tMatrix a;
	fn_00500b46( &a, *(tPoint3 *)&m00[0], g_0092f61c * *(float *)&m00[16] + *(float *)&m00[12] );
	tMatrix b;
	b.mIdentity();
	b.mTranslate( pos.x, pos.y, pos.z );
	b.mMult( a );
	renderer->vfunction57( &b );
	float f2 = *(float *)&m00[20] * 0.1f;
	float f = *(float *)&m00[20] * 0.1f;
	renderer->vfunction76( 1.0f, 1.0f, 1.0f );
	renderer->vfunction67( 7 );
	renderer->vfunction73( g_00966ab0, g_00966ab4 );
	renderer->vfunction69( -f, 0.0f, 0.0f );
	renderer->vfunction73( g_00966ab8, g_00966ab4 );
	renderer->vfunction69( f, 0.0f, 0.0f );
	renderer->vfunction73( g_00966ab8, g_00966abc );
	renderer->vfunction69( f2, *(float *)&m00[20], 0.0f );
	renderer->vfunction73( g_00966ab0, g_00966abc );
	renderer->vfunction69( -f2, *(float *)&m00[20], 0.0f );
	renderer->vfunction68();
}

extern "C" double cos( double );
extern "C" double sin( double );

// HYPOTHESIS: builds the rotation matrix of an angle (radians) about an axis, in tMatrix's layout.
// FUNCTION: STARFLEETOP 0x00500b46
void fn_00500b46( tMatrix *m, tPoint3 axis, float angle )
{
	float c = (float)cos( angle );
	float s = (float)sin( angle );
	axis.mNormalize();
	float t = 1.0f - c;
	float *f = (float *)m;
	*((unsigned char *)m + 0x40) = 0;
	f[0] = axis.x * axis.x * t + c;
	float xy = axis.y * axis.x * t;
	f[1] = xy - axis.z * s;
	float xz = axis.z * axis.x * t;
	f[2] = axis.y * s + xz;
	f[4] = axis.z * s + xy;
	f[5] = axis.y * axis.y * t + c;
	float yz = axis.z * axis.y * t;
	f[6] = yz - axis.x * s;
	f[8] = xz - axis.y * s;
	f[9] = axis.x * s + yz;
	f[10] = axis.z * axis.z * t + c;
	f[11] = 0.0f;
	f[7] = 0.0f;
	f[3] = 0.0f;
	f[14] = 0.0f;
	f[13] = 0.0f;
	f[12] = 0.0f;
	f[15] = 1.0f;
}

