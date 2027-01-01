// Unit:      unsorted/tKlingonOutlinedRedicle.cpp
// Functions: 0x0049bef9 to 0x0049bf84, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_004b2b56_target.h"
#include "unsorted/tKlingonOutlinedRedicle.h"

const float g_007a0b28 = 64.0f;
const float g_007a0b2c = 10.0f;

extern char g_009178fd;
// HYPOTHESIS: three targeting reticle texture handles.
extern long g_0084f000[3];
extern float g_0084eff0;	// the radius on the screen
extern float g_00917848;	// the size of the markers
extern tMatrix gMatrix_00917850;
// HYPOTHESIS: the texture coordinates of two opposite corners, of the three bars and of the marker.
extern tPoint2 g_009178a8[2];
extern tPoint2 g_009178c8[2];
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the object is unnamed; its class is read from the vftable it stores.
// FUNCTION: STARFLEETOP 0x0049bef9
tKlingonOutlinedRedicle g_009177c8;

// HYPOTHESIS: the pointer tMyHud3D.cpp reaches the reticle through.
#define gObject_009177c0_VALUE fn_emit_004b2b56( &g_009177c8 )
// FUNCTION: STARFLEETOP 0x0049bf1a
tObject_004b2b56_target *gObject_009177c0 = gObject_009177c0_VALUE;

// FUNCTION: STARFLEETOP 0x0049bf25
void fn_0049bf25()
{
	if( !g_009178fd )
	{
		g_0084f000[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084f000[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084f000[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
	}
	g_009178fd = 1;
}

// FUNCTION: STARFLEETOP 0x0049bf84
void tKlingonOutlinedRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_0049bf25();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
			view->mSetCameraMtx( gMatrix_00917850 );
			view->mSetModelMtx( gMatrix_00917850 );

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
			g_0084eff0 = fabs( screen.x / screen.w - field_0c.x );
			if( g_0084eff0 < g_007a0b2c )
				g_0084eff0 = g_007a0b2c;
			else if( g_0084eff0 > field_04 )
				g_0084eff0 = field_04;
			if( g_0084eff0 < g_007a0b28 )
				g_00917848 = g_0084eff0;
			else
				g_00917848 = g_007a0b28;

			unsigned char zTest = view->mEnableZTest( 0 );
			if( g_0091a234 )
				view->mPrimitiveTexID( g_0084f000[g_0091a230 ? 1 : 2] );
			else
				view->mPrimitiveTexID( g_0084f000[0] );
			view->mVtxColor( fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7() );

			tMatrix matrix;
			matrix.mIdentity();
			matrix.mTranslate( field_0c.x, field_0c.y, field_0c.z );
			// MATCH-ONLY: x and y in locals; passed directly, the third vertex's x is stored before
			// the view is loaded for the call, and the marker's 0.25f and 0.4f fold into one constant.
			float x, y;
			for( int i = 0; i < 3; i++ )
			{
				view->mSetModelMtx( matrix );
				view->mBeginPrimitive( (ePrimitiveType)7 );
				view->mVtxTexCoord( g_009178a8[0].u, g_009178a8[0].v );
				view->mVtxCoord( -( g_0084eff0 * 0.85f ), g_0084eff0 * 0.75f, 0.0f );
				view->mVtxTexCoord( g_009178a8[1].u, g_009178a8[0].v );
				view->mVtxCoord( g_0084eff0 * 0.85f, g_0084eff0 * 0.75f, 0.0f );
				view->mVtxTexCoord( g_009178a8[1].u, g_009178a8[1].v );
				y = g_0084eff0 * 0.75f + g_00917848 * 0.15f;
				x = g_0084eff0 * 0.85f;
				view->mVtxCoord( x, y, 0.0f );
				view->mVtxTexCoord( g_009178a8[0].u, g_009178a8[1].v );
				y = g_0084eff0 * 0.75f + g_00917848 * 0.15f;
				view->mVtxCoord( -( g_0084eff0 * 0.85f ), y, 0.0f );
				view->mEndPrimitive();
				matrix.mRotZRadians( kPi * 0.66f );
			}

			view->mSetModelMtx( gMatrix_00917850 );
			view->mBeginPrimitive( (ePrimitiveType)7 );
			view->mVtxTexCoord( g_009178c8[0].u, g_009178c8[0].v );
			view->mVtxCoord( field_0c.x - g_00917848 * 0.1f, field_0c.y + ( g_0084eff0 * 0.75f + g_00917848 * 0.25f ), field_0c.z );
			view->mVtxTexCoord( g_009178c8[1].u, g_009178c8[0].v );
			view->mVtxCoord( field_0c.x + g_00917848 * 0.1f, field_0c.y + ( g_0084eff0 * 0.75f + g_00917848 * 0.25f ), field_0c.z );
			view->mVtxTexCoord( g_009178c8[1].u, g_009178c8[1].v );
			y = g_0084eff0 * 0.75f + g_00917848 * 0.25f;
			view->mVtxCoord( field_0c.x + g_00917848 * 0.1f, field_0c.y + ( y + g_00917848 * 0.4f ), field_0c.z );
			view->mVtxTexCoord( g_009178c8[0].u, g_009178c8[1].v );
			y = g_0084eff0 * 0.75f + g_00917848 * 0.25f;
			view->mVtxCoord( field_0c.x - g_00917848 * 0.1f, field_0c.y + ( y + g_00917848 * 0.4f ), field_0c.z );
			view->mEndPrimitive();
			view->mEnableZTest( zTest );
			view->mSetCameraMtx( gMatrix_0092f5b8 );
		}
	}
}
