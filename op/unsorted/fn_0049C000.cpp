// Unit:      unsorted/fn_0049C000.cpp
// Functions: 0x0049ca78 to 0x0049cb08, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tLyranRedicle.h"
#include "unsorted/tObject_004b2b56_target.h"
#include "unsorted/tWinClockGlobal.h"

extern const float g_007a0ba8;
const float g_007a0bac = 10.0f;
const float g_007a0bb0 = 2.0f;
const float g_007a0bb4 = 32.0f;
extern const float g_007961b0;
extern const float g_007961b4;
extern const float g_007961b8;
extern const float g_007961cc;
extern const float g_00796d60;
extern const float g_00799ed0;
extern const float g_007a08f8;
extern const float g_007a0920;
extern const float g_007a0924;
extern const float g_007a097c;
extern const float g_007a098c;
extern const float g_007a0a98;
extern const float g_007a0ab8;
extern const float g_007a0b54;
extern const float g_007a0bb8;
extern const float g_007a0bbc;

float fn_004baeb1( float value );
// MATCH-ONLY: a literal passed through an inline function is loaded from the literal pool, as the
// original does at 0x0049ca15.
inline float fn_emit_0049ca15( float value ) { return fn_004baeb1( value ); }

extern char g_00917aa0;
extern float g_00917aa4;	// the time in seconds at which the entity was first marked
extern float g_0084f05c;	// the radius on the screen
// HYPOTHESIS: three crosshair texture handles.
extern long g_0084f060[3];
extern float g_00917940;	// the size of a crosshair bar
extern tMatrix gMatrix_00917948;
// HYPOTHESIS: the texture coordinates of two opposite corners of a bar, for each frame of the
// opening animation; the second table is used while g_0091a234 is set.
extern tPoint2 g_00917990[8][2];
extern tPoint2 g_00917a10[8][2];
extern bool g_0091a230;	// HYPOTHESIS: a flag that picks one of the two noise textures
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: a global matrix at 0x00917948. The original registers an empty destructor for it, but
// a tMatrix with one in this file gives 0x0049cb08 an exception frame the original does not have.
// FUNCTION: STARFLEETOP 0x0049c516
tMatrix gMatrix_00917948;

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no parenthesis.
#define g_00917990_VALUE { \
	{ { fn_emit_0049ca15( 0.0f ), fn_emit_0049ca15( 255.0f ) }, { fn_004baeb1( g_007961cc ), fn_004baeb1( g_007a0bbc ) } }, \
	{ { fn_emit_0049ca15( 0.0f ), fn_004baeb1( g_007a0a98 ) }, { fn_004baeb1( g_007961cc ), fn_004baeb1( g_007a098c ) } }, \
	{ { fn_emit_0049ca15( 0.0f ), fn_004baeb1( g_007a097c ) }, { fn_004baeb1( g_007961cc ), fn_004baeb1( g_007a0bb8 ) } }, \
	{ { fn_emit_0049ca15( 0.0f ), fn_004baeb1( g_007a0920 ) }, { fn_004baeb1( g_007961cc ), fn_004baeb1( g_007961b8 ) } }, \
	{ { fn_emit_0049ca15( 0.0f ), fn_004baeb1( g_007961cc ) }, { fn_004baeb1( g_007961cc ), fn_004baeb1( g_007a0ab8 ) } }, \
	{ { fn_emit_0049ca15( 0.0f ), fn_004baeb1( g_007a0924 ) }, { fn_004baeb1( g_007961cc ), fn_004baeb1( g_007961b4 ) } }, \
	{ { fn_emit_0049ca15( 0.0f ), fn_004baeb1( g_007a08f8 ) }, { fn_004baeb1( g_007961cc ), fn_004baeb1( g_007961b0 ) } }, \
	{ { fn_emit_0049ca15( 0.0f ), fn_004baeb1( g_00799ed0 ) }, { fn_004baeb1( g_007961cc ), fn_emit_0049ca15( 0.0f ) } } }
// FUNCTION: STARFLEETOP 0x0049c52d
tPoint2 g_00917990[8][2] = g_00917990_VALUE;

// MATCH-ONLY: a macro for the same reason as g_00917990_VALUE.
#define g_00917a10_VALUE { \
	{ { fn_004baeb1( g_00796d60 ), fn_emit_0049ca15( 255.0f ) }, { fn_004baeb1( g_007a0b54 ), fn_004baeb1( g_007a0bbc ) } }, \
	{ { fn_004baeb1( g_00796d60 ), fn_004baeb1( g_007a0a98 ) }, { fn_004baeb1( g_007a0b54 ), fn_004baeb1( g_007a098c ) } }, \
	{ { fn_004baeb1( g_00796d60 ), fn_004baeb1( g_007a097c ) }, { fn_004baeb1( g_007a0b54 ), fn_004baeb1( g_007a0bb8 ) } }, \
	{ { fn_004baeb1( g_00796d60 ), fn_004baeb1( g_007a0920 ) }, { fn_004baeb1( g_007a0b54 ), fn_004baeb1( g_007961b8 ) } }, \
	{ { fn_004baeb1( g_00796d60 ), fn_004baeb1( g_007961cc ) }, { fn_004baeb1( g_007a0b54 ), fn_004baeb1( g_007a0ab8 ) } }, \
	{ { fn_004baeb1( g_00796d60 ), fn_004baeb1( g_007a0924 ) }, { fn_004baeb1( g_007a0b54 ), fn_004baeb1( g_007961b4 ) } }, \
	{ { fn_004baeb1( g_00796d60 ), fn_004baeb1( g_007a08f8 ) }, { fn_004baeb1( g_007a0b54 ), fn_004baeb1( g_007961b0 ) } }, \
	{ { fn_004baeb1( g_00796d60 ), fn_004baeb1( g_00799ed0 ) }, { fn_004baeb1( g_007a0b54 ), fn_emit_0049ca15( 0.0f ) } } }
// FUNCTION: STARFLEETOP 0x0049c791
tPoint2 g_00917a10[8][2] = g_00917a10_VALUE;

// MATCH-ONLY: a macro for the same reason as g_00917990_VALUE.
#define g_00917a90_VALUE { \
	{ fn_004baeb1( g_007961b8 ), fn_emit_0049ca15( 255.0f ) }, \
	{ fn_emit_0049ca15( 255.0f ), fn_004baeb1( g_007a0bbc ) } }
// FUNCTION: STARFLEETOP 0x0049ca15
tPoint2 g_00917a90[2] = g_00917a90_VALUE;

// HYPOTHESIS: the size of a crosshair bar starts at its largest.
// FUNCTION: STARFLEETOP 0x0049ca6d
float g_00917940 = g_007a0ba8;

const float g_007a0ba8 = 64.0f;

// FUNCTION: STARFLEETOP 0x0049ca78
void fn_0049ca78()
{
	if( !g_00917aa0 )
	{
		g_0084f060[0] = g_008cc620->vfunction2( "assets/textures/L-crosshair-bar.bmp", 1, 0, 0 );
		g_0084f060[1] = g_008cc620->vfunction2( "assets/textures/L-crosshair-bar-noise1.bmp", 1, 0, 0 );
		g_0084f060[2] = g_008cc620->vfunction2( "assets/textures/L-crosshair-bar-noise2.bmp", 1, 0, 0 );
	}
	g_00917aa0 = 1;
}

// HYPOTHESIS: the object is unnamed; its class is read from the vftable it stores.
// FUNCTION: STARFLEETOP 0x0049cadc
tLyranRedicle g_00917928;

// HYPOTHESIS: the pointer tMyHud3D.cpp reaches the reticle through.
#define gObject_00917920_VALUE fn_emit_004b2b56( &g_00917928 )
// FUNCTION: STARFLEETOP 0x0049cafd
tObject_004b2b56_target *gObject_00917920 = gObject_00917920_VALUE;

// FUNCTION: STARFLEETOP 0x0049cb08
void tLyranRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_0049ca78();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
			if( physical->fID != field_08 )
			{
				field_08 = physical->fID;
				g_00917aa4 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds();
			}
			view->mSetCameraMtx( gMatrix_00917948 );
			view->mSetModelMtx( gMatrix_00917948 );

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
			g_0084f05c = fabs( screen.x / screen.w - field_0c.x );
			if( g_0084f05c < g_007a0bac )
				g_0084f05c = g_007a0bac;
			else if( g_0084f05c > field_04 )
				g_0084f05c = field_04;
			if( g_0084f05c < g_007a0ba8 )
				g_00917940 = g_0084f05c;
			else
				g_00917940 = g_007a0ba8;

			int frame = 7;
			float angle = 0.0f;
			float opening = ( tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_00917aa4 ) * g_007a0bb0;
			if( opening < 1.0f )
			{
				g_0084f05c *= opening;
				g_00917940 *= opening;
				frame = opening * 8.0f;
				angle = ( 1.0f - opening ) * kPi;
			}
			float growing = ( tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_00917aa4 ) * g_007a0bb4;
			if( growing < 1.0f )
				g_00917940 *= growing;

			tMatrix matrix;
			matrix.mIdentity();
			matrix.mTranslate( field_0c.x, field_0c.y, field_0c.z );
			matrix.mRotZRadians( angle );

			unsigned char zTest = view->mEnableZTest( 0 );
			if( g_0091a234 )
				view->mPrimitiveTexID( g_0084f060[g_0091a230 ? 1 : 2] );
			else
				view->mPrimitiveTexID( g_0084f060[0] );
			view->mVtxColor( fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7() );
			for( int i = 0; i < 3; i++ )
			{
				// MATCH-ONLY: x and y in locals for the third vertex; passed directly, the loads
				// around its call and the fourth vertex's come in another order.
				float x, y;
				view->mSetModelMtx( matrix );
				if( g_0091a234 )
				{
					view->mBeginPrimitive( (ePrimitiveType)7 );
					view->mVtxTexCoord( g_00917a10[frame][0].u, g_00917a10[frame][0].v );
					y = -( g_00917940 * 0.15f ) - g_0084f05c;
					view->mVtxCoord( -g_00917940, y, 0.0f );
					view->mVtxTexCoord( g_00917a10[frame][1].u, g_00917a10[frame][0].v );
					y = -( g_00917940 * 0.15f ) - g_0084f05c;
					view->mVtxCoord( g_00917940, y, 0.0f );
					view->mVtxTexCoord( g_00917a10[frame][1].u, g_00917a10[frame][1].v );
					y = g_00917940 * 0.15f - g_0084f05c;
					x = g_00917940;
					view->mVtxCoord( x, y, 0.0f );
					view->mVtxTexCoord( g_00917a10[frame][0].u, g_00917a10[frame][1].v );
					y = g_00917940 * 0.15f - g_0084f05c;
					view->mVtxCoord( -g_00917940, y, 0.0f );
				}
				else
				{
					view->mBeginPrimitive( (ePrimitiveType)7 );
					view->mVtxTexCoord( g_00917990[frame][0].u, g_00917990[frame][0].v );
					y = -( g_00917940 * 0.15f ) - g_0084f05c;
					view->mVtxCoord( -g_00917940, y, 0.0f );
					view->mVtxTexCoord( g_00917990[frame][1].u, g_00917990[frame][0].v );
					y = -( g_00917940 * 0.15f ) - g_0084f05c;
					view->mVtxCoord( g_00917940, y, 0.0f );
					view->mVtxTexCoord( g_00917990[frame][1].u, g_00917990[frame][1].v );
					y = g_00917940 * 0.15f - g_0084f05c;
					x = g_00917940;
					view->mVtxCoord( x, y, 0.0f );
					view->mVtxTexCoord( g_00917990[frame][0].u, g_00917990[frame][1].v );
					y = g_00917940 * 0.15f - g_0084f05c;
					view->mVtxCoord( -g_00917940, y, 0.0f );
				}
				view->mEndPrimitive();
				matrix.mRotZRadians( kPi * 0.66f );
			}
			view->mEnableZTest( zTest );
			view->mSetCameraMtx( gMatrix_0092f5b8 );
		}
	}
}
