// Unit:      unsorted/tMirakRedicle.cpp
// Functions: 0x0049d741 to 0x0049d798, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_004b2b56_target.h"
#include "unsorted/tTargetRedicle.h"
#include "unsorted/tWinClockGlobal.h"

// The class named in RTTI (vftable 0x007a0c28). No constructor or destructor is declared, as for the
// other reticles.
class tMirakRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049d798
};

void fn_0049e0a4( tPoint2 *out, float x, float y, float angle );

const float g_007a0be0 = 64.0f;
const float g_007a0be4 = 10.0f;
const float g_007a0be8 = 0.5f;
const float g_007a0bec = 4.0f;

extern char g_00917bbc;
// HYPOTHESIS: the Mirak reticle texture handle.
extern long g_0084f154;
extern float g_0084f150;	// the radius on the screen
extern float g_00917ae8;	// the radius, at most 64
extern tMatrix gMatrix_00917af0;
// HYPOTHESIS: the texture coordinates of two opposite corners, for each state, of the corner piece
// and of the bars.
extern tPoint2 g_00917b38[4][2];
extern tPoint2 g_00917b78[4][2];
extern float g_00917bb8;	// the time in seconds at which the entity was first marked
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the reticle object at 0x00917ad0.
// FUNCTION: STARFLEETOP 0x0049d741
tMirakRedicle g_00917ad0;

// HYPOTHESIS: the pointer tMyHud3D.cpp reaches the reticle through.
#define gObject_00917ac8_VALUE fn_emit_004b2b56( &g_00917ad0 )
// FUNCTION: STARFLEETOP 0x0049d762
tObject_004b2b56_target *gObject_00917ac8 = gObject_00917ac8_VALUE;

// FUNCTION: STARFLEETOP 0x0049d76d
void fn_0049d76d()
{
	if( !g_00917bbc )
	{
		g_0084f154 = g_008cc620->vfunction2( "assets/textures/MirakReticles.bmp", 1, 0, 0 );
	}
	g_00917bbc = 1;
}

// A length in units of half the marker's size.
#define SIZE( a ) ( g_007a0be8 * g_00917ae8 * a )
// A vertex at a point relative to the entity, mirrored into the quarter being drawn.
#define VERTEX( point ) view->mVtxCoord( field_0c.x + signX * point.x, field_0c.y + signY * point.y, field_0c.z )

// HYPOTHESIS: only the operand order of nineteen products differs: from the third vertex's x on, the
// original loads the sign and multiplies by the point, and this loads the point first.
// Tried: both orders in the source, twelve separate points, the signs as floats or declared before the
// points, x and y in locals for the vertices or for the turned points. More expressions before a
// product make the change of order come earlier; the first five products then change too.
// Three arrays of four points move the change two products earlier (99.67%); an inline function around
// &points[n] or the sum written product first changes nothing; SIZE as an inline function loses the fchs.
// -SIZE( a ) + SIZE( b ), or an inline function for one mirrored coordinate, gives the same code as here.
// All 24 products load the point first with an inline function for the whole vertex (99.62%), and with
// twelve separate points and the time split into two more locals (99.60%, and the points lie elsewhere).
// FUNCTION: STARFLEETOP 0x0049d798
void tMirakRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_0049d76d();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
			if( physical->fID != field_08 )
			{
				field_08 = physical->fID;
				g_00917bb8 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds();
			}
			view->mSetCameraMtx( gMatrix_00917af0 );
			view->mSetModelMtx( gMatrix_00917af0 );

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
			g_0084f150 = fabs( screen.x / screen.w - field_0c.x );
			if( g_0084f150 < g_007a0be4 )
				g_0084f150 = g_007a0be4;
			else if( g_0084f150 > field_04 )
				g_0084f150 = field_04;
			if( g_0084f150 < g_007a0be0 )
				g_00917ae8 = g_0084f150;
			else
				g_00917ae8 = g_007a0be0;

			unsigned char zTest = view->mEnableZTest( 0 );
			view->mPrimitiveTexID( g_0084f154 );
			float time = ( tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_00917bb8 ) * g_007a0bec;
			if( time > 1.0f )
				time = 1.0f;
			int image;
			if( g_0091a234 )
				image = g_0091a230 ? 2 : 3;
			else
				image = 0;
			view->mVtxColor( fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7() );

			// The pieces turn into place during the first quarter of a second.
			float angle = ( 1.0f - time ) * kPi / 2.0;
			tPoint2 points[3][4];	// the corner piece, the upright bar and the level bar
			fn_0049e0a4( &points[0][0], -SIZE( 2.45 ), -SIZE( 2.4 ), angle );
			fn_0049e0a4( &points[0][1], SIZE( 2.15 ) - SIZE( 2.45 ), -SIZE( 2.4 ), angle );
			fn_0049e0a4( &points[0][2], SIZE( 2.15 ) - SIZE( 2.45 ), SIZE( 1.85 ) - SIZE( 2.4 ), angle );
			fn_0049e0a4( &points[0][3], -SIZE( 2.45 ), SIZE( 1.85 ) - SIZE( 2.4 ), angle );
			fn_0049e0a4( &points[1][0], -SIZE( 0.4 ), -SIZE( 2.65 ), angle );
			fn_0049e0a4( &points[1][1], SIZE( 0.375 ) - SIZE( 0.4 ), -SIZE( 2.65 ), angle );
			fn_0049e0a4( &points[1][2], SIZE( 0.375 ) - SIZE( 0.4 ), SIZE( 0.65 ) - SIZE( 2.65 ), angle );
			fn_0049e0a4( &points[1][3], -SIZE( 0.4 ), SIZE( 0.65 ) - SIZE( 2.65 ), angle );
			fn_0049e0a4( &points[2][0], -SIZE( 2.25 ), -SIZE( 0.65 ), angle );
			fn_0049e0a4( &points[2][1], SIZE( 0.375 ) - SIZE( 2.25 ), -SIZE( 0.65 ), angle );
			fn_0049e0a4( &points[2][2], SIZE( 0.375 ) - SIZE( 2.25 ), 0.0f, angle );
			fn_0049e0a4( &points[2][3], -SIZE( 2.25 ), 0.0f, angle );

			view->mBeginPrimitive( (ePrimitiveType)7 );
			// The same three pieces in each quarter of the screen around the entity.
			for( int i = 0; i < 4; i++ )
			{
				int signX = ( i & 2 ) ? -1 : 1;
				int signY = ( i & 1 ) ? -1 : 1;

				view->mVtxTexCoord( g_00917b38[image][0].u, g_00917b38[image][0].v );
				VERTEX( points[0][0] );
				view->mVtxTexCoord( g_00917b38[image][1].u, g_00917b38[image][0].v );
				VERTEX( points[0][1] );
				view->mVtxTexCoord( g_00917b38[image][1].u, g_00917b38[image][1].v );
				VERTEX( points[0][2] );
				view->mVtxTexCoord( g_00917b38[image][0].u, g_00917b38[image][1].v );
				VERTEX( points[0][3] );

				view->mVtxTexCoord( g_00917b78[image][0].u, g_00917b78[image][0].v );
				VERTEX( points[1][0] );
				view->mVtxTexCoord( g_00917b78[image][1].u, g_00917b78[image][0].v );
				VERTEX( points[1][1] );
				view->mVtxTexCoord( g_00917b78[image][1].u, g_00917b78[image][1].v );
				VERTEX( points[1][2] );
				view->mVtxTexCoord( g_00917b78[image][0].u, g_00917b78[image][1].v );
				VERTEX( points[1][3] );

				view->mVtxTexCoord( g_00917b78[image][1].u, g_00917b78[image][1].v );
				VERTEX( points[2][0] );
				view->mVtxTexCoord( g_00917b78[image][0].u, g_00917b78[image][1].v );
				VERTEX( points[2][1] );
				view->mVtxTexCoord( g_00917b78[image][0].u, g_00917b78[image][0].v );
				VERTEX( points[2][2] );
				view->mVtxTexCoord( g_00917b78[image][1].u, g_00917b78[image][0].v );
				VERTEX( points[2][3] );
			}
			view->mEndPrimitive();
			view->mEnableZTest( zTest );
			view->mSetCameraMtx( gMatrix_0092f5b8 );
		}
	}
}
