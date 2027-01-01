// Unit:      unsorted/tMirakOutlinedRedicle.cpp
// Functions: 0x0049e136 to 0x0049e18d, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_004b2b56_target.h"
#include "unsorted/tMirakOutlinedRedicle.h"

const float g_007a0be0 = 64.0f;
const float g_007a0be4 = 10.0f;
const float g_007a0be8 = 0.5f;

extern char g_00917bbd;
// HYPOTHESIS: the outlined Mirak reticle texture handle.
extern long g_0084f158;
extern float g_0084f150;	// the radius on the screen
extern float g_00917ae8;	// the radius, at most 64
extern tMatrix gMatrix_00917af0;
// HYPOTHESIS: the texture coordinates of two opposite corners, of the corner piece and of the bars.
extern tPoint2 g_00917b48[2];
extern tPoint2 g_00917b88[2];
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the reticle object at 0x00917ab0.
// FUNCTION: STARFLEETOP 0x0049e136
tMirakOutlinedRedicle g_00917ab0;

// HYPOTHESIS: the pointer tMyHud3D.cpp reaches the reticle through.
#define gObject_00917aa8_VALUE fn_emit_004b2b56( &g_00917ab0 )
// FUNCTION: STARFLEETOP 0x0049e157
tObject_004b2b56_target *gObject_00917aa8 = gObject_00917aa8_VALUE;

// FUNCTION: STARFLEETOP 0x0049e162
void fn_0049e162()
{
	if( !g_00917bbd )
	{
		g_0084f158 = g_008cc620->vfunction2( "assets/textures/MirakReticles.bmp", 1, 0, 0 );
	}
	g_00917bbd = 1;
}

// A length in units of half the marker's size; the outer edge of a piece, and its inner edge.
#define SIZE( a ) ( g_007a0be8 * g_00917ae8 * a )
#define OUTER( center, sign, a ) center - sign * SIZE( a )
#define INNER( center, sign, a, b ) center + sign * ( SIZE( b ) - SIZE( a ) )

// FUNCTION: STARFLEETOP 0x0049e18d
void tMirakOutlinedRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_0049e162();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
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
			view->mPrimitiveTexID( g_0084f158 );
			view->mVtxColor( 1.0f, 1.0f, 1.0f );
			view->mBeginPrimitive( (ePrimitiveType)7 );
			// The same three pieces in each quarter of the screen around the entity.
			for( int i = 0; i < 4; i++ )
			{
				int signX = ( i & 2 ) ? -1 : 1;
				int signY = ( i & 1 ) ? -1 : 1;

				view->mVtxTexCoord( g_00917b48[0].u, g_00917b48[0].v );
				view->mVtxCoord( OUTER( field_0c.x, signX, 2.45 ), OUTER( field_0c.y, signY, 2.4 ), field_0c.z );
				view->mVtxTexCoord( g_00917b48[1].u, g_00917b48[0].v );
				view->mVtxCoord( INNER( field_0c.x, signX, 2.45, 2.15 ), OUTER( field_0c.y, signY, 2.4 ), field_0c.z );
				view->mVtxTexCoord( g_00917b48[1].u, g_00917b48[1].v );
				view->mVtxCoord( INNER( field_0c.x, signX, 2.45, 2.15 ), INNER( field_0c.y, signY, 2.4, 1.85 ), field_0c.z );
				view->mVtxTexCoord( g_00917b48[0].u, g_00917b48[1].v );
				view->mVtxCoord( OUTER( field_0c.x, signX, 2.45 ), INNER( field_0c.y, signY, 2.4, 1.85 ), field_0c.z );

				view->mVtxTexCoord( g_00917b88[0].u, g_00917b88[0].v );
				view->mVtxCoord( OUTER( field_0c.x, signX, 0.4 ), OUTER( field_0c.y, signY, 2.65 ), field_0c.z );
				view->mVtxTexCoord( g_00917b88[1].u, g_00917b88[0].v );
				view->mVtxCoord( INNER( field_0c.x, signX, 0.4, 0.375 ), OUTER( field_0c.y, signY, 2.65 ), field_0c.z );
				view->mVtxTexCoord( g_00917b88[1].u, g_00917b88[1].v );
				view->mVtxCoord( INNER( field_0c.x, signX, 0.4, 0.375 ), INNER( field_0c.y, signY, 2.65, 0.65 ), field_0c.z );
				view->mVtxTexCoord( g_00917b88[0].u, g_00917b88[1].v );
				view->mVtxCoord( OUTER( field_0c.x, signX, 0.4 ), INNER( field_0c.y, signY, 2.65, 0.65 ), field_0c.z );

				view->mVtxTexCoord( g_00917b88[1].u, g_00917b88[1].v );
				view->mVtxCoord( OUTER( field_0c.x, signX, 2.25 ), OUTER( field_0c.y, signY, 0.65 ), field_0c.z );
				view->mVtxTexCoord( g_00917b88[0].u, g_00917b88[1].v );
				view->mVtxCoord( INNER( field_0c.x, signX, 2.25, 0.375 ), OUTER( field_0c.y, signY, 0.65 ), field_0c.z );
				view->mVtxTexCoord( g_00917b88[0].u, g_00917b88[0].v );
				view->mVtxCoord( INNER( field_0c.x, signX, 2.25, 0.375 ), field_0c.y, field_0c.z );
				view->mVtxTexCoord( g_00917b88[1].u, g_00917b88[0].v );
				view->mVtxCoord( OUTER( field_0c.x, signX, 2.25 ), field_0c.y, field_0c.z );
			}
			view->mEndPrimitive();
			view->mEnableZTest( zTest );
			view->mSetCameraMtx( gMatrix_0092f5b8 );
		}
	}
}
