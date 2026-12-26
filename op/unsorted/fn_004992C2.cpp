// Unit:      unsorted/fn_004992C2.cpp
// Functions: 0x004992c2 to 0x00499b2d, 8 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>
#include "Tiger/tvectormath.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/fn_008cc620_object.h"

// HYPOTHESIS: the class named in RTTI (vtable 0x007a0ac4, four slots); its bases there,
// tHydranBaseRedicle and tTargetRedicle, are left out, and only the members used here are declared.
class tHydranRedicle {
public:
	virtual void fn_00499b2d();    // +0x00; HYPOTHESIS: the signature
	virtual void fn_00499661( tView3D *view );    // +0x04
	virtual void fn_00499887( tView3D *view, bool large, int sign, float x, float y );    // +0x08
	virtual void fn_004999da( tView3D *view, bool large, int sign, float x, float y );    // +0x0c

	float fn_004bcaa7();
};

extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern int g_0091a234;
extern bool g_0091a230;
// HYPOTHESIS: the Hydran reticle's texture handles: plain, then two with noise.
extern long g_0084ee74[3];
extern float g_0084ee64;	// HYPOTHESIS: the ring's outer radius
extern float g_00917624;
extern float g_00917520[32][2];	// HYPOTHESIS: the ring's unit circle

extern char g_009176e0;
// HYPOTHESIS: the targeting reticle's texture handles: plain, then two with noise.
extern long g_0084ee68[3];
const float g_007a0a68 = 1.0f / 32.0f;

extern "C" double fn_00737fa4( double );	// HYPOTHESIS: the C library's cos

// FUNCTION: STARFLEETOP 0x00499529
void fn_00499529()
{
	if( !g_009176e0 )
	{
		g_0084ee68[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084ee68[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084ee68[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
		g_0084ee74[0] = g_008cc620->vfunction2( "assets/textures/HydranRedicleCircle.bmp", 1, 0, 0 );
		g_0084ee74[1] = g_008cc620->vfunction2( "assets/textures/HydranRedicleCircle-noise1.bmp", 1, 0, 0 );
		g_0084ee74[2] = g_008cc620->vfunction2( "assets/textures/HydranRedicleCircle-noise2.bmp", 1, 0, 0 );
		for( int i = 0; i < 32; i++ )
		{
			g_00917520[i][0] = sin( i * g_007a0a68 * kPi * 2.0 );
			g_00917520[i][1] = fn_00737fa4( i * g_007a0a68 * kPi * 2.0 );
		}
	}
	g_009176e0 = 1;
}

// FUNCTION: STARFLEETOP 0x00499661
void tHydranRedicle::fn_00499661( tView3D *view )
{
	float now = g_0092f61c;
	float phase = now - (int)now;

	if( g_0091a234 )
		view->mPrimitiveTexID( g_0084ee74[g_0091a230 ? 1 : 2] );
	else
		view->mPrimitiveTexID( g_0084ee74[0] );
	view->mVtxColor( fn_004bcaa7() * 0.6f, fn_004bcaa7() * 0.6f, fn_004bcaa7() * 0.6f );
	view->mBeginPrimitive( (ePrimitiveType)7 );
	for( int i = 0; i < 32; i++ )
	{
		int next = i + 1;
		if( next >= 32 )
			next = 0;
		float outer = g_0084ee64;
		float inner = outer - g_00917624 * 0.15f;
		float t0 = i / 32.0f;
		float t1 = ( i + 1 ) / 32.0f;
		float u0 = t0 * 4.0f + phase;
		float u1 = t1 * 4.0f + phase;

		view->mVtxTexCoord( u0, 1.0f );
		view->mVtxCoord( outer * g_00917520[i][0], outer * g_00917520[i][1], 0.0f );
		view->mVtxTexCoord( u1, 1.0f );
		view->mVtxCoord( outer * g_00917520[next][0], outer * g_00917520[next][1], 0.0f );
		view->mVtxTexCoord( u1, 0.5f );
		view->mVtxCoord( inner * g_00917520[next][0], inner * g_00917520[next][1], 0.0f );
		view->mVtxTexCoord( u0, 0.5f );
		view->mVtxCoord( inner * g_00917520[i][0], inner * g_00917520[i][1], 0.0f );
	}
	view->mEndPrimitive();
}

// HYPOTHESIS: the texture coordinates (left, top, right, bottom) of the large and the small mark.
extern float g_009176a0[2][4];

// FUNCTION: STARFLEETOP 0x00499887
void tHydranRedicle::fn_00499887( tView3D *view, bool large, int sign, float x, float y )
{
	// MATCH-ONLY: without the casts the compiler folds the two constants into one.
	float size = large ? (float)( g_00917624 * 0.175f ) : (float)( g_00917624 * 0.175f ) * 0.5f;
	int i = large ? 0 : 1;

	view->mVtxTexCoord( g_009176a0[i][0], g_009176a0[i][1] );
	view->mVtxCoord( x * sign, y * sign, 0.0f );
	view->mVtxTexCoord( g_009176a0[i][2], g_009176a0[i][1] );
	view->mVtxCoord( ( x + size ) * sign, y * sign, 0.0f );
	view->mVtxTexCoord( g_009176a0[i][2], g_009176a0[i][3] );
	view->mVtxCoord( ( x + size ) * sign, ( y + size ) * sign, 0.0f );
	view->mVtxTexCoord( g_009176a0[i][0], g_009176a0[i][3] );
	view->mVtxCoord( x * sign, ( y + size ) * sign, 0.0f );
}

// HYPOTHESIS: the texture coordinates of a second pair of marks, laid out as the first pair's.
extern float g_009176c0[2][4];

// FUNCTION: STARFLEETOP 0x004999da
void tHydranRedicle::fn_004999da( tView3D *view, bool large, int sign, float x, float y )
{
	// MATCH-ONLY: without the casts the compiler folds the two constants into one.
	float size = large ? (float)( g_00917624 * 0.175f ) : (float)( g_00917624 * 0.175f ) * 0.5f;
	int i = large ? 0 : 1;

	view->mVtxTexCoord( g_009176c0[i][0], g_009176c0[i][1] );
	view->mVtxCoord( x * sign, y * sign, 0.0f );
	view->mVtxTexCoord( g_009176c0[i][2], g_009176c0[i][1] );
	view->mVtxCoord( ( x + size ) * sign, y * sign, 0.0f );
	view->mVtxTexCoord( g_009176c0[i][2], g_009176c0[i][3] );
	view->mVtxCoord( ( x + size ) * sign, ( y + size ) * sign, 0.0f );
	view->mVtxTexCoord( g_009176c0[i][0], g_009176c0[i][3] );
	view->mVtxCoord( x * sign, ( y + size ) * sign, 0.0f );
}
