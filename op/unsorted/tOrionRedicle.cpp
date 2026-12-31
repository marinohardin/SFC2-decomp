#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tObject_004b2b56_target.h"
#include "unsorted/tOrionRedicle.h"
#include "unsorted/tWinClockGlobal.h"

const float g_007a0c80 = 64.0f;
const float g_007a0c84 = 10.0f;
const float g_007a0c88 = 320.0f;
const float g_007a0c8c = 4.0f;
const float g_007a0c90 = 1.0f;

extern char g_00917c94;
// HYPOTHESIS: the Orion reticle texture handle.
extern long g_0084f1cc;
extern float g_0084f1c8;	// the radius on the screen
extern float g_00917c00;	// the size of the brackets
extern tMatrix gMatrix_00917c08;
// HYPOTHESIS: the texture coordinates of two opposite corners of a bracket, for each state; the
// first pair is not read here.
extern tPoint2 g_00917c50[4][2];
extern float g_00917c90;	// the time in seconds at which the entity was first marked
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the object is unnamed; its class is read from the vftable it stores.
// FUNCTION: STARFLEETOP 0x0049ea08
tOrionRedicle g_00917be8;

// HYPOTHESIS: the pointer tMyHud3D.cpp reaches the reticle through.
#define gObject_00917be0_VALUE fn_emit_004b2b56( &g_00917be8 )
// FUNCTION: STARFLEETOP 0x0049ea29
tObject_004b2b56_target *gObject_00917be0 = gObject_00917be0_VALUE;

// FUNCTION: STARFLEETOP 0x0049ea34
void fn_0049ea34()
{
	if( !g_00917c94 )
	{
		g_0084f1cc = g_008cc620->vfunction2( "assets/textures/Orion_reticle.bmp", 1, 0, 0 );
	}
	g_00917c94 = 1;
}

// FUNCTION: STARFLEETOP 0x0049ea5f
void tOrionRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_0049ea34();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
			if( physical->fID != field_08 )
			{
				field_08 = physical->fID;
				g_00917c90 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds();
			}
			view->mSetCameraMtx( gMatrix_00917c08 );
			view->mSetModelMtx( gMatrix_00917c08 );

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
			g_0084f1c8 = fabs( screen.x / screen.w - field_0c.x );
			if( g_0084f1c8 < g_007a0c84 )
				g_0084f1c8 = g_007a0c84;
			else if( g_0084f1c8 > field_04 )
				g_0084f1c8 = field_04;
			if( g_0084f1c8 < g_007a0c80 )
				g_00917c00 = g_0084f1c8;
			else
				g_00917c00 = g_007a0c80;

			unsigned char zTest = view->mEnableZTest( 0 );
			view->mPrimitiveTexID( g_0084f1cc );
			int image;
			if( g_0091a234 )
				image = g_0091a230 ? 2 : 3;
			else
				image = 1;
			view->mVtxColor( fn_004bcaa7() * g_007a0c90, fn_004bcaa7() * g_007a0c90, fn_004bcaa7() * g_007a0c90 );

			// The two brackets slide in from the sides.
			float slide;
			float time = ( tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_00917c90 ) * g_007a0c8c;
			if( time < 1.0f )
				slide = ( 1.0f - time ) * g_007a0c88;
			else
				slide = 0.0f;

			// MATCH-ONLY: the position and the size in locals for the third and sixth vertices; passed
			// directly, the view is loaded for the call at another point of the sum.
			float x, y, width, height;
			view->mBeginPrimitive( (ePrimitiveType)7 );
			view->mVtxTexCoord( g_00917c50[image][0].u, g_00917c50[image][0].v );
			view->mVtxCoord( field_0c.x - g_0084f1c8 - slide, field_0c.y - g_0084f1c8, field_0c.z );
			view->mVtxTexCoord( g_00917c50[image][1].u, g_00917c50[image][0].v );
			view->mVtxCoord( field_0c.x - g_0084f1c8 - slide + g_00917c00 * 0.4f, field_0c.y - g_0084f1c8, field_0c.z );
			view->mVtxTexCoord( g_00917c50[image][1].u, g_00917c50[image][1].v );
			width = g_00917c00 * 0.4f;
			height = g_0084f1c8 * 2.0f;
			x = field_0c.x - g_0084f1c8 - slide;
			y = field_0c.y - g_0084f1c8;
			view->mVtxCoord( x + width, y + height, field_0c.z );
			view->mVtxTexCoord( g_00917c50[image][0].u, g_00917c50[image][1].v );
			view->mVtxCoord( field_0c.x - g_0084f1c8 - slide, field_0c.y - g_0084f1c8 + g_0084f1c8 * 2.0f, field_0c.z );

			view->mVtxTexCoord( g_00917c50[image][0].u, g_00917c50[image][0].v );
			view->mVtxCoord( field_0c.x + g_0084f1c8 + slide, field_0c.y - g_0084f1c8, field_0c.z );
			view->mVtxTexCoord( g_00917c50[image][1].u, g_00917c50[image][0].v );
			width = g_00917c00 * 0.4f;
			x = field_0c.x + g_0084f1c8 + slide;
			view->mVtxCoord( x - width, field_0c.y - g_0084f1c8, field_0c.z );
			view->mVtxTexCoord( g_00917c50[image][1].u, g_00917c50[image][1].v );
			view->mVtxCoord( field_0c.x + g_0084f1c8 + slide - g_00917c00 * 0.4f, field_0c.y - g_0084f1c8 + g_0084f1c8 * 2.0f, field_0c.z );
			view->mVtxTexCoord( g_00917c50[image][0].u, g_00917c50[image][1].v );
			view->mVtxCoord( field_0c.x + g_0084f1c8 + slide, field_0c.y - g_0084f1c8 + g_0084f1c8 * 2.0f, field_0c.z );
			view->mEndPrimitive();
			view->mEnableZTest( zTest );
			view->mSetCameraMtx( gMatrix_0092f5b8 );
		}
	}
}
