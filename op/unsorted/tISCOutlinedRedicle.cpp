// Unit:      unsorted/tISCOutlinedRedicle.cpp
// Functions: 0x0049ae63 to 0x0049aeba, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tISCOutlinedRedicle.h"

const float g_007a0af8 = 64.0f;
const float g_007a0afc = 10.0f;

extern char g_009177bd;
// HYPOTHESIS: the ISC outlined reticle texture handle.
extern long g_0084ef84;
extern float g_0084ef7c;	// the radius on the screen
extern float g_00917728;	// the radius, at most 64
extern tMatrix gMatrix_00917730;
extern float g_00917778[4][4];	// HYPOTHESIS: the texture rectangles: left, top, right, bottom
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the reticle object at 0x009176f0.
// FUNCTION: STARFLEETOP 0x0049ae63
tISCOutlinedRedicle g_009176f0;

// FUNCTION: STARFLEETOP 0x0049ae8f
void fn_0049ae8f()
{
	if( !g_009177bd )
	{
		g_0084ef84 = g_008cc620->vfunction2( "assets/textures/ISCRedicle.bmp", 1, 0, 0 );
	}
	g_009177bd = 1;
}

// HYPOTHESIS: one instruction differs in order: for the sixth vertex the original loads z before
// the push for it, this code after it. A local for z moves the spot, but not to the original's order.
// FUNCTION: STARFLEETOP 0x0049aeba
void tISCOutlinedRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_0049ae8f();
	if( !entity || !view )
		return;
	tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
	if( !physical )
		return;

	view->mSetCameraMtx( gMatrix_00917730 );
	view->mSetModelMtx( gMatrix_00917730 );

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
	g_0084ef7c = fabs( screen.x / screen.w - field_0c.x );
	if( g_0084ef7c < g_007a0afc )
		g_0084ef7c = g_007a0afc;
	else if( g_0084ef7c > field_04 )
		g_0084ef7c = field_04;
	if( g_0084ef7c < g_007a0af8 )
		g_00917728 = g_0084ef7c;
	else
		g_00917728 = g_007a0af8;

	unsigned char zTest = view->mEnableZTest( 0 );
	view->mPrimitiveTexID( g_0084ef84 );
	view->mVtxColor( 1.0f, 1.0f, 1.0f );
	view->mBeginPrimitive( (ePrimitiveType)7 );
	view->mVtxTexCoord( g_00917778[2][0], g_00917778[2][1] );
	view->mVtxCoord( field_0c.x - g_0084ef7c, field_0c.y - g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[2][2], g_00917778[2][1] );
	view->mVtxCoord( field_0c.x - g_0084ef7c + g_0084ef7c * 0.4f, field_0c.y - g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[2][2], g_00917778[2][3] );
	view->mVtxCoord( field_0c.x - g_0084ef7c + g_0084ef7c * 0.4f, field_0c.y + g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[2][0], g_00917778[2][3] );
	view->mVtxCoord( field_0c.x - g_0084ef7c, field_0c.y + g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[2][0], g_00917778[2][1] );
	view->mVtxCoord( field_0c.x + g_0084ef7c, field_0c.y - g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[2][2], g_00917778[2][1] );
	view->mVtxCoord( field_0c.x + g_0084ef7c - g_0084ef7c * 0.4f, field_0c.y - g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[2][2], g_00917778[2][3] );
	view->mVtxCoord( field_0c.x + g_0084ef7c - g_0084ef7c * 0.4f, field_0c.y + g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[2][0], g_00917778[2][3] );
	view->mVtxCoord( field_0c.x + g_0084ef7c, field_0c.y + g_0084ef7c, field_0c.z );
	view->mEndPrimitive();
	view->mEnableZTest( zTest );
	view->mSetCameraMtx( gMatrix_0092f5b8 );
}
