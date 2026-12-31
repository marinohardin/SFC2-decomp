// Unit:      unsorted/tHydranRedicle.cpp
// Functions: 0x004992c2 to 0x00499b2d, 8 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>
#include "Source/entity/entity_physical.h"
#include "Tiger/tvectormath.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tHydranBaseRedicle.h"
#include "unsorted/tWinClockGlobal.h"
#include "unsorted/fn_008cc620_object.h"

// The class named in RTTI (vtable 0x007a0ac4, four slots).
class tHydranRedicle : public tHydranBaseRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );    // +0x00
	virtual void fn_00499661( tView3D *view );    // +0x04
	virtual void fn_00499887( tView3D *view, bool large, int sign, float x, float y );    // +0x08
	virtual void fn_004999da( tView3D *view, bool large, int sign, float x, float y );    // +0x0c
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
// HYPOTHESIS: the largest size of the marks and the smallest radius.
extern const float g_007a0a60;
const float g_007a0a64 = 10.0f;
const float g_007a0a68 = 1.0f / 32.0f;
const float g_007a0a70 = 2.0f;

float fn_004baeb1( float x );

// MATCH-ONLY: the initial value in a macro; the manifest tool reads a global's definition only when
// its line has no parentheses.
#define OUTLINE_COLOUR tPoint3( fn_004baeb1( 152.0f ), fn_004baeb1( 106.0f ), fn_004baeb1( 170.0f ) )

extern "C" int atexit( void (*func)(void) );
void fn_004bd431();

// HYPOTHESIS: the exit registration of gMatrix_00917638, written as a function: it pushes the
// empty cleanup at 0x004bd431, and a destructor on tMatrix here changes 0x00499b2d.
// FUNCTION: STARFLEETOP 0x0049929a
void fn_0049929a()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x004992ab
tMatrix gMatrix_00917638;

// HYPOTHESIS: the outline's colour of the Hydran outlined reticle.
// FUNCTION: STARFLEETOP 0x004992c2
tPoint3 g_00917628 = OUTLINE_COLOUR;

// HYPOTHESIS: the pixel positions of two texture rectangles, held in constants, as in
// fn_00496000.cpp: the original loads each one from memory.
extern const float g_007961b8;
extern const float g_007a0918;
extern const float g_007a0978;
extern const float g_007a0a84;
extern const float g_007a0a88;
extern const float g_007a0a8c;

// MATCH-ONLY: a macro for the same reason as OUTLINE_COLOUR.
#define g_00917680_VALUE { \
	fn_004baeb1( g_007a0a8c ), fn_004baeb1( g_007a0978 ), fn_004baeb1( g_007a0a88 ), fn_004baeb1( g_007a0a84 ), \
	fn_004baeb1( g_007961b8 ), fn_004baeb1( g_007a0978 ), fn_004baeb1( g_007a0918 ), fn_004baeb1( g_007a0a84 ) }
// HYPOTHESIS: the texture coordinates (left, top, right, bottom) of two rectangles; 0x00499b2d
// reads the first one, for the four corners.
// FUNCTION: STARFLEETOP 0x00499316
float g_00917680[8] = g_00917680_VALUE;

extern const float g_007961b4;
extern const float g_007a0a90;
extern const float g_007a0a94;
extern const float g_007a0a98;
extern const float g_007a0a9c;
extern const float g_007a0aa0;
extern const float g_007a0aa4;
extern const float g_007a0aa8;
extern const float g_007a0aac;
extern const float g_007a0ab0;
extern const float g_007a0ab4;
extern const float g_007a0ab8;
extern const float g_007a0abc;

// MATCH-ONLY: a literal passed through an inline function is loaded from the literal pool, as the
// original does at 0x004993be.
inline float fn_emit_004993be( float value ) { return fn_004baeb1( value ); }

// MATCH-ONLY: macros for the same reason as OUTLINE_COLOUR.
#define g_009176a0_VALUE { \
	{ fn_004baeb1( g_007a0aa0 ), fn_emit_004993be( 255.0f ), fn_004baeb1( g_007a0a9c ), fn_004baeb1( g_007a0a98 ) }, \
	{ fn_004baeb1( g_007a0a94 ), fn_emit_004993be( 255.0f ), fn_004baeb1( g_007a0a90 ), fn_004baeb1( g_007a0a98 ) } }
#define g_009176c0_VALUE { \
	{ fn_004baeb1( g_007a0abc ), fn_004baeb1( g_007a0ab8 ), fn_004baeb1( g_007a0ab4 ), fn_004baeb1( g_007961b4 ) }, \
	{ fn_004baeb1( g_007a0ab0 ), fn_004baeb1( g_007a0aac ), fn_004baeb1( g_007a0aa8 ), fn_004baeb1( g_007a0aa4 ) } }

// HYPOTHESIS: the texture coordinates (left, top, right, bottom) of the large and the small mark.
// FUNCTION: STARFLEETOP 0x004993be
float g_009176a0[2][4] = g_009176a0_VALUE;

// HYPOTHESIS: the texture coordinates of a second pair of marks, laid out as the first pair's.
// FUNCTION: STARFLEETOP 0x00499466
float g_009176c0[2][4] = g_009176c0_VALUE;

// FUNCTION: STARFLEETOP 0x0049950e
float g_00917624 = g_007a0a60;

extern const float g_007a0a74;

// HYPOTHESIS: the brightness of the marks.
// FUNCTION: STARFLEETOP 0x0049951e
float g_00917620 = g_007a0a74;

// MATCH-ONLY: defined after g_00917624, which the original sets at startup from the stored value.
extern const float g_007a0a60 = 64.0f;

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
			g_00917520[i][0] = cos( i * g_007a0a68 * kPi * 2.0 );
			g_00917520[i][1] = sin( i * g_007a0a68 * kPi * 2.0 );
		}
	}
	g_009176e0 = 1;
}

// 0.6, a constant of its own: only this function reads it, and the literal 0.6f is pooled at 0x00797284.
extern const float g_007a0a78;

// HYPOTHESIS: the reticle object at 0x00917508.
// FUNCTION: STARFLEETOP 0x00499635
tHydranRedicle g_00917508;

// MATCH-ONLY: a pointer initialised from an address alone is filled in at link time; the
// original stores it at startup, as VC6 does when an inline function supplies the value.
static inline tTargetRedicle* fn_emit_00499656()
{
	return &g_00917508;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_00499656_value fn_emit_00499656()

// HYPOTHESIS: a pointer to the reticle object; its name and type are not known.
// FUNCTION: STARFLEETOP 0x00499656
tTargetRedicle* g_00917500 = fn_emit_00499656_value;

// FUNCTION: STARFLEETOP 0x00499661
void tHydranRedicle::fn_00499661( tView3D *view )
{
	float now = g_0092f61c;
	float phase = now - (int)now;

	if( g_0091a234 )
		view->mPrimitiveTexID( g_0084ee74[g_0091a230 ? 1 : 2] );
	else
		view->mPrimitiveTexID( g_0084ee74[0] );
	view->mVtxColor( fn_004bcaa7() * g_007a0a78, fn_004bcaa7() * g_007a0a78, fn_004bcaa7() * g_007a0a78 );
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




extern float g_009176e4;	// the time in seconds at which the entity was first marked
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// FUNCTION: STARFLEETOP 0x00499b2d
void tHydranRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_00499529();
	if( !entity || !view )
		return;
	tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
	if( !physical )
		return;

	if( physical->fID != field_08 )
	{
		field_08 = physical->fID;
		g_009176e4 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds();
	}
	view->mSetCameraMtx( gMatrix_00917638 );
	view->mSetModelMtx( gMatrix_00917638 );

	tPoint3 pos = physical->vfunction29( tPoint3( 0.0f, 0.0f, 0.0f ), false );
	gMatrix_0092f5b8.mTransform( pos );
	tPoint4 screen;
	gMatrix_0092f528.mTransform( screen, pos );
	float scale = 1.0f / screen.w;
	field_0c.x = screen.x * scale;
	field_0c.y = screen.y * scale;
	field_0c.z = 0.0f;

	tPoint3 edge = pos + tPoint3( entity->vfunction14(), 0.0f, 0.0f );
	gMatrix_0092f528.mTransform( screen, edge );
	g_0084ee64 = fabs( screen.x / screen.w - field_0c.x );
	if( g_0084ee64 < g_007a0a64 )
		g_0084ee64 = g_007a0a64;
	else if( g_0084ee64 > field_04 )
		g_0084ee64 = field_04;
	if( g_0084ee64 < g_007a0a60 )
		g_00917624 = g_0084ee64;
	else
		g_00917624 = g_007a0a60;
	float phase = ( tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_009176e4 ) * g_007a0a70;
	if( phase < 1.0f )
		g_0084ee64 *= phase;

	tMatrix model;
	model.mIdentity();
	model.mTranslate( field_0c.x, field_0c.y, field_0c.z );
	if( phase < 1.0f )
		model.mRotZRadians( ( 1.0f - phase ) * kPi );
	view->mSetModelMtx( model );
	unsigned char ztest = view->mEnableZTest( 0 );

	fn_00499661( view );

	if( g_0091a234 )
		view->mPrimitiveTexID( g_0084ee68[g_0091a230 ? 1 : 2] );
	else
		view->mPrimitiveTexID( g_0084ee68[0] );
	view->mVtxColor( fn_004bcaa7() * g_00917620, fn_004bcaa7() * g_00917620, fn_004bcaa7() * g_00917620 );
	view->mBeginPrimitive( (ePrimitiveType)7 );
	for( int i = 0; i < 2; i++ )
	{
		int side = i ? 1 : -1;
		float size, x, y, mark;

		view->mVtxTexCoord( g_00917680[0], g_00917680[1] );
		size = g_00917624 * 0.6f;
		x = -( size * 0.25f );
		y = -( size * 0.125f + g_0084ee64 );
		view->mVtxCoord( x * side, y * side, 0.0f );
		view->mVtxTexCoord( g_00917680[2], g_00917680[1] );
		size = g_00917624 * 0.6f;
		x = -( size * 0.25f );
		y = -( size * 0.125f + g_0084ee64 );
		view->mVtxCoord( ( x + size ) * side, y * side, 0.0f );
		view->mVtxTexCoord( g_00917680[2], g_00917680[3] );
		size = g_00917624 * 0.6f;
		x = -( size * 0.25f );
		y = -( size * 0.125f + g_0084ee64 );
		view->mVtxCoord( ( x + size ) * side, ( y + size ) * side, 0.0f );
		view->mVtxTexCoord( g_00917680[0], g_00917680[3] );
		size = g_00917624 * 0.6f;
		x = -( size * 0.25f );
		y = -( size * 0.125f + g_0084ee64 );
		view->mVtxCoord( x * side, ( y + size ) * side, 0.0f );

		// MATCH-ONLY: the casts keep the constants from being folded into one, and the last mark's
		// position is built up in locals; passed directly, the arguments are pushed at another point.
		if( g_0091a234 )
		{
			mark = (float)( g_00917624 * 0.175f ) * 0.5f;
			size = g_00917624 * 0.6f;
			fn_004999da( view, false, side, -( size * 0.25f ) - mark, -mark - g_0084ee64 );
			fn_004999da( view, false, side, -( (float)( g_00917624 * 0.6f ) * 0.25f ) - (float)( g_00917624 * 0.175f ) * 0.5f, g_00917624 * 0.15f - g_0084ee64 );
			size = g_00917624 * 0.6f;
			x = -( size * 0.25f );
			fn_004999da( view, false, side, x + size, (float)( (float)( g_00917624 * 0.175f ) * 0.5f ) * -0.5f - g_0084ee64 );
			size = g_00917624 * 0.6f;
			x = -( size * 0.25f );
			mark = (float)( g_00917624 * 0.175f ) * 0.5f;
			x -= mark;
			y = g_00917624 * 0.15f;
			y -= g_0084ee64;
			fn_004999da( view, true, side, x + size, y );
		}
		else
		{
			mark = (float)( g_00917624 * 0.175f ) * 0.5f;
			size = g_00917624 * 0.6f;
			fn_00499887( view, false, side, -( size * 0.25f ) - mark, -mark - g_0084ee64 );
			fn_00499887( view, false, side, -( (float)( g_00917624 * 0.6f ) * 0.25f ) - (float)( g_00917624 * 0.175f ) * 0.5f, g_00917624 * 0.15f - g_0084ee64 );
			size = g_00917624 * 0.6f;
			x = -( size * 0.25f );
			fn_00499887( view, false, side, x + size, (float)( (float)( g_00917624 * 0.175f ) * 0.5f ) * -0.5f - g_0084ee64 );
			size = g_00917624 * 0.6f;
			x = -( size * 0.25f );
			mark = (float)( g_00917624 * 0.175f ) * 0.5f;
			x -= mark;
			y = g_00917624 * 0.15f;
			y -= g_0084ee64;
			fn_00499887( view, true, side, x + size, y );
		}
	}
	view->mEndPrimitive();
	view->mEnableZTest( ztest );
	view->mSetCameraMtx( gMatrix_0092f5b8 );
}
