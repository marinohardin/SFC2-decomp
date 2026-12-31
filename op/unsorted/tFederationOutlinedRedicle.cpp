// Unit:      unsorted/tFederationOutlinedRedicle.cpp
// Functions: 0x004978d4 to 0x0049795f, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tTargetRedicle.h"

// No constructor or destructor is declared, as for the other outlined reticles; the vftable at
// 0x007a0950 has one slot. The function uses no member past the base's.
class tFederationOutlinedRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );	// 0x0049795f
};

const float g_007a08d0 = 64.0f;
const float g_007a08d4 = 10.0f;

extern char g_009172dd;
// HYPOTHESIS: three targeting reticle texture handles.
extern long g_0084ec60[3];
extern float g_0084ec50;	// the radius on the screen
extern float g_00917238;	// the size of the brackets
extern float g_00917240;	// the colour of the two bars
extern float g_00917244;
extern float g_00917248;
extern tMatrix gMatrix_00917250;
// HYPOTHESIS: the texture coordinates of two opposite corners of a bracket.
extern tPoint2 g_009172a8[2];
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the reticle object at 0x00917150.
// FUNCTION: STARFLEETOP 0x004978d4
tFederationOutlinedRedicle g_00917150;

// MATCH-ONLY: a pointer initialised from an address alone is filled in at link time; the
// original stores it at startup, as VC6 does when an inline function supplies the value.
static inline tTargetRedicle* fn_emit_004978f5()
{
	return &g_00917150;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_004978f5_value fn_emit_004978f5()

// HYPOTHESIS: a pointer to the reticle object; its name and type are not known.
// FUNCTION: STARFLEETOP 0x004978f5
tTargetRedicle* g_00917148 = fn_emit_004978f5_value;

// FUNCTION: STARFLEETOP 0x00497900
void fn_00497900()
{
	if( !g_009172dd )
	{
		g_0084ec60[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084ec60[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084ec60[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
	}
	g_009172dd = 1;
}

// FUNCTION: STARFLEETOP 0x0049795f
void tFederationOutlinedRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_00497900();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
			view->mSetCameraMtx( gMatrix_00917250 );
			view->mSetModelMtx( gMatrix_00917250 );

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
			g_0084ec50 = fabs( screen.x / screen.w - field_0c.x );
			if( g_0084ec50 < g_007a08d4 )
				g_0084ec50 = g_007a08d4;
			else if( g_0084ec50 > field_04 )
				g_0084ec50 = field_04;
			if( g_0084ec50 < g_007a08d0 )
				g_00917238 = g_0084ec50;
			else
				g_00917238 = g_007a08d0;

			unsigned char zTest = view->mEnableZTest( 0 );
			if( g_0091a234 )
				view->mPrimitiveTexID( g_0084ec60[g_0091a230 ? 1 : 2] );
			else
				view->mPrimitiveTexID( g_0084ec60[0] );
			view->mVtxColor( fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7() );

			// MATCH-ONLY: the corners in locals, and half and gap below; passed directly, the view is
			// loaded for the later calls at another point.
			float x, y;
			view->mBeginPrimitive( (ePrimitiveType)7 );
			view->mVtxTexCoord( g_009172a8[0].u, g_009172a8[0].v );
			view->mVtxCoord( field_0c.x - g_0084ec50, field_0c.y - g_0084ec50, field_0c.z );
			view->mVtxTexCoord( g_009172a8[1].u, g_009172a8[0].v );
			x = field_0c.x - g_0084ec50;
			view->mVtxCoord( x + g_00917238 * 0.4f, field_0c.y - g_0084ec50, field_0c.z );
			view->mVtxTexCoord( g_009172a8[1].u, g_009172a8[1].v );
			x = field_0c.x - g_0084ec50;
			y = field_0c.y - g_0084ec50;
			view->mVtxCoord( x + g_00917238 * 0.4f, y + g_00917238 * 0.25f, field_0c.z );
			view->mVtxTexCoord( g_009172a8[0].u, g_009172a8[1].v );
			y = field_0c.y - g_0084ec50;
			view->mVtxCoord( field_0c.x - g_0084ec50, y + g_00917238 * 0.25f, field_0c.z );

			view->mVtxTexCoord( g_009172a8[0].u, g_009172a8[0].v );
			view->mVtxCoord( field_0c.x + g_0084ec50, field_0c.y - g_0084ec50, field_0c.z );
			view->mVtxTexCoord( g_009172a8[1].u, g_009172a8[0].v );
			x = field_0c.x + g_0084ec50;
			view->mVtxCoord( x - g_00917238 * 0.4f, field_0c.y - g_0084ec50, field_0c.z );
			view->mVtxTexCoord( g_009172a8[1].u, g_009172a8[1].v );
			x = field_0c.x + g_0084ec50;
			y = field_0c.y - g_0084ec50;
			view->mVtxCoord( x - g_00917238 * 0.4f, y + g_00917238 * 0.25f, field_0c.z );
			view->mVtxTexCoord( g_009172a8[0].u, g_009172a8[1].v );
			y = field_0c.y - g_0084ec50;
			view->mVtxCoord( field_0c.x + g_0084ec50, y + g_00917238 * 0.25f, field_0c.z );

			view->mVtxTexCoord( g_009172a8[0].u, g_009172a8[0].v );
			view->mVtxCoord( field_0c.x + g_0084ec50, field_0c.y + g_0084ec50, field_0c.z );
			view->mVtxTexCoord( g_009172a8[1].u, g_009172a8[0].v );
			x = field_0c.x + g_0084ec50;
			view->mVtxCoord( x - g_00917238 * 0.4f, field_0c.y + g_0084ec50, field_0c.z );
			view->mVtxTexCoord( g_009172a8[1].u, g_009172a8[1].v );
			x = field_0c.x + g_0084ec50;
			y = field_0c.y + g_0084ec50;
			view->mVtxCoord( x - g_00917238 * 0.4f, y - g_00917238 * 0.25f, field_0c.z );
			view->mVtxTexCoord( g_009172a8[0].u, g_009172a8[1].v );
			y = field_0c.y + g_0084ec50;
			view->mVtxCoord( field_0c.x + g_0084ec50, y - g_00917238 * 0.25f, field_0c.z );

			view->mVtxTexCoord( g_009172a8[0].u, g_009172a8[0].v );
			view->mVtxCoord( field_0c.x - g_0084ec50, field_0c.y + g_0084ec50, field_0c.z );
			view->mVtxTexCoord( g_009172a8[1].u, g_009172a8[0].v );
			x = field_0c.x - g_0084ec50;
			view->mVtxCoord( x + g_00917238 * 0.4f, field_0c.y + g_0084ec50, field_0c.z );
			view->mVtxTexCoord( g_009172a8[1].u, g_009172a8[1].v );
			x = field_0c.x - g_0084ec50;
			y = field_0c.y + g_0084ec50;
			view->mVtxCoord( x + g_00917238 * 0.4f, y - g_00917238 * 0.25f, field_0c.z );
			view->mVtxTexCoord( g_009172a8[0].u, g_009172a8[1].v );
			y = field_0c.y + g_0084ec50;
			view->mVtxCoord( field_0c.x - g_0084ec50, y - g_00917238 * 0.25f, field_0c.z );
			view->mEndPrimitive();

			float thick = g_00917238 * 0.02f;
			float half = g_00917238 * 0.06f;
			float width = half * 2.0f - thick;
			float gap = g_00917238 * 0.25f;
			float height = g_0084ec50 - gap - thick;
			view->mPrimitiveTexID( 0 );
			view->mVtxColor( fn_004bcaa7() * g_00917240, fn_004bcaa7() * g_00917244, fn_004bcaa7() * g_00917248 );
			view->mBeginPrimitive( (ePrimitiveType)3 );
			view->mVtxCoord( field_0c.x - g_0084ec50, field_0c.y - height, field_0c.z );
			view->mVtxCoord( field_0c.x - g_0084ec50 + width, field_0c.y - height, field_0c.z );
			view->mVtxCoord( field_0c.x - g_0084ec50 + width, field_0c.y + height, field_0c.z );
			view->mVtxCoord( field_0c.x - g_0084ec50, field_0c.y + height, field_0c.z );
			view->mEndPrimitive();
			view->mBeginPrimitive( (ePrimitiveType)3 );
			view->mVtxCoord( field_0c.x + g_0084ec50, field_0c.y - height, field_0c.z );
			view->mVtxCoord( field_0c.x + g_0084ec50 - width, field_0c.y - height, field_0c.z );
			view->mVtxCoord( field_0c.x + g_0084ec50 - width, field_0c.y + height, field_0c.z );
			view->mVtxCoord( field_0c.x + g_0084ec50, field_0c.y + height, field_0c.z );
			view->mEndPrimitive();
			view->mEnableZTest( zTest );
			view->mSetCameraMtx( gMatrix_0092f5b8 );
		}
	}
}
