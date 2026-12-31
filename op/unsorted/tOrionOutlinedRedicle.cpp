#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tOrionOutlinedRedicle.h"

const float g_007a0c80 = 64.0f;
const float g_007a0c84 = 10.0f;

extern char g_00917c95;
// HYPOTHESIS: the outlined Orion reticle texture handle.
extern long g_0084f1d0;
extern float g_0084f1c8;	// the radius on the screen
extern float g_00917c00;	// the size of the brackets
extern tMatrix gMatrix_00917c08;
// HYPOTHESIS: the texture coordinates of two opposite corners of a bracket, for each state; only
// the first pair is read here.
extern tPoint2 g_00917c50[4][2];
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the object is unnamed; its class is read from the vftable it stores.
// FUNCTION: STARFLEETOP 0x0049ef75
tOrionOutlinedRedicle g_00917bc8;

// MATCH-ONLY: a pointer initialised from an address alone is filled in at link time; the
// original stores it at startup, as VC6 does when an inline function supplies the value.
static inline tTargetRedicle* fn_emit_0049ef96()
{
	return &g_00917bc8;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_0049ef96_value fn_emit_0049ef96()

// HYPOTHESIS: a pointer to the reticle object; its name and type are not known.
// FUNCTION: STARFLEETOP 0x0049ef96
tTargetRedicle* g_00917bc0 = fn_emit_0049ef96_value;

// FUNCTION: STARFLEETOP 0x0049efa1
void fn_0049efa1()
{
	if( !g_00917c95 )
	{
		g_0084f1d0 = g_008cc620->vfunction2( "assets/textures/Orion_Reticle.bmp", 1, 0, 0 );
	}
	g_00917c95 = 1;
}

// FUNCTION: STARFLEETOP 0x0049efcc
void tOrionOutlinedRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_0049efa1();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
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
			view->mPrimitiveTexID( g_0084f1d0 );
			view->mVtxColor( fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7() );

			// MATCH-ONLY: parts of the second, third and fourth vertices in locals; passed directly, the
			// loads for the third and sixth texture coordinates are scheduled in another order.
			float x, y, width, height;
			view->mBeginPrimitive( (ePrimitiveType)7 );
			view->mVtxTexCoord( g_00917c50[0][0].u, g_00917c50[0][0].v );
			view->mVtxCoord( field_0c.x - g_0084f1c8, field_0c.y - g_0084f1c8, field_0c.z );
			view->mVtxTexCoord( g_00917c50[0][1].u, g_00917c50[0][0].v );
			x = field_0c.x - g_0084f1c8;
			view->mVtxCoord( x + g_00917c00 * 0.4f, field_0c.y - g_0084f1c8, field_0c.z );
			view->mVtxTexCoord( g_00917c50[0][1].u, g_00917c50[0][1].v );
			width = g_00917c00 * 0.4f;
			height = g_0084f1c8 * 2.0f;
			x = field_0c.x - g_0084f1c8;
			y = field_0c.y - g_0084f1c8;
			view->mVtxCoord( x + width, y + height, field_0c.z );
			view->mVtxTexCoord( g_00917c50[0][0].u, g_00917c50[0][1].v );
			height = g_0084f1c8 * 2.0f;
			y = field_0c.y - g_0084f1c8;
			view->mVtxCoord( field_0c.x - g_0084f1c8, y + height, field_0c.z );

			view->mVtxTexCoord( g_00917c50[0][0].u, g_00917c50[0][0].v );
			view->mVtxCoord( field_0c.x + g_0084f1c8, field_0c.y - g_0084f1c8, field_0c.z );
			view->mVtxTexCoord( g_00917c50[0][1].u, g_00917c50[0][0].v );
			view->mVtxCoord( field_0c.x + g_0084f1c8 - g_00917c00 * 0.4f, field_0c.y - g_0084f1c8, field_0c.z );
			view->mVtxTexCoord( g_00917c50[0][1].u, g_00917c50[0][1].v );
			view->mVtxCoord( field_0c.x + g_0084f1c8 - g_00917c00 * 0.4f, field_0c.y - g_0084f1c8 + g_0084f1c8 * 2.0f, field_0c.z );
			view->mVtxTexCoord( g_00917c50[0][0].u, g_00917c50[0][1].v );
			view->mVtxCoord( field_0c.x + g_0084f1c8, field_0c.y - g_0084f1c8 + g_0084f1c8 * 2.0f, field_0c.z );
			view->mEndPrimitive();
			view->mEnableZTest( zTest );
			view->mSetCameraMtx( gMatrix_0092f5b8 );
		}
	}
}
