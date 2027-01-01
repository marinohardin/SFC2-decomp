// Unit:      unsorted/tRomulanOutlinedRedicle.cpp
// Functions: 0x004a54ce to 0x004a5559, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tTargetRedicle.h"

// The class name and its base come from RTTI (vftable 0x007a0f2c with one slot).
class tRomulanOutlinedRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );
};

const float g_007a0f00 = 64.0f;
const float g_007a0f04 = 10.0f;

extern float g_0084fb5c;	// the radius on the screen
// HYPOTHESIS: three handles for the outlined targeting textures.
extern long g_0084fb6c[3];
extern float g_00917d20[3];	// the outline's colour
extern float g_00917d3c;	// the radius, at most 64
extern tMatrix gMatrix_00917d40;
extern tPoint2 g_00917d88[2];	// HYPOTHESIS: the texture coordinates of two opposite corners of a marker
extern char g_00917d9d;
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the empire's reticle, a global object; its name is not known.
// FUNCTION: STARFLEETOP 0x004a54ce
tRomulanOutlinedRedicle g_00917ce8;

class tObject_004b2b56_target;

// MATCH-ONLY: a pointer initialised from an address alone is filled in at link time; the
// original stores it at startup, as VC6 does when an inline function supplies the value.
static inline tObject_004b2b56_target* fn_emit_004a54ef()
{
	return (tObject_004b2b56_target*)&g_00917ce8;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_004a54ef_value fn_emit_004a54ef()

// HYPOTHESIS: a pointer to the reticle object, under the name tMyHud3D.cpp reads it by.
// FUNCTION: STARFLEETOP 0x004a54ef
tObject_004b2b56_target* gObject_00917ce0 = fn_emit_004a54ef_value;

// FUNCTION: STARFLEETOP 0x004a54fa
void fn_004a54fa()
{
	if ( !g_00917d9d )
	{
		g_0084fb6c[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084fb6c[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noices1.bmp", 1, 0, 0 );
		g_0084fb6c[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noices2.bmp", 1, 0, 0 );
	}
	g_00917d9d = 1;
}

// FUNCTION: STARFLEETOP 0x004a5559
void tRomulanOutlinedRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_004a54fa();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
			view->mSetCameraMtx( gMatrix_00917d40 );
			view->mSetModelMtx( gMatrix_00917d40 );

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
			g_0084fb5c = fabs( screen.x / screen.w - field_0c.x );
			if( g_0084fb5c < g_007a0f04 )
				g_0084fb5c = g_007a0f04;
			else if( g_0084fb5c > field_04 )
				g_0084fb5c = field_04;
			if( g_0084fb5c < g_007a0f00 )
				g_00917d3c = g_0084fb5c;
			else
				g_00917d3c = g_007a0f00;

			unsigned char zTest = view->mEnableZTest( 0 );
			view->mPrimitiveTexID( 0 );

			float width, height, border;
			view->mVtxColor( fn_004bcaa7() * g_00917d20[0], fn_004bcaa7() * g_00917d20[1], fn_004bcaa7() * g_00917d20[2] );
			view->mBeginPrimitive( (ePrimitiveType)3 );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - border, field_0c.y - height - border, field_0c.z );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + ( width + border ), field_0c.y - height - border, field_0c.z );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + ( width + border ), field_0c.y + ( height + border ), field_0c.z );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - border, field_0c.y + ( height + border ), field_0c.z );
			view->mEndPrimitive();

			view->mBeginPrimitive( (ePrimitiveType)3 );
			view->mVtxCoord( field_0c.x - g_0084fb5c * 1.1f, field_0c.y - g_0084fb5c * 0.5f, field_0c.z );
			view->mVtxCoord( field_0c.x + g_0084fb5c * 1.1f, field_0c.y - g_0084fb5c * 0.5f, field_0c.z );
			view->mVtxCoord( field_0c.x + g_0084fb5c * 0.9f, field_0c.y + g_0084fb5c * 0.5f, field_0c.z );
			view->mVtxCoord( field_0c.x - g_0084fb5c * 0.9f, field_0c.y + g_0084fb5c * 0.5f, field_0c.z );
			view->mEndPrimitive();

			if( g_0091a234 )
				view->mPrimitiveTexID( g_0084fb6c[g_0091a230 ? 1 : 2] );
			else
				view->mPrimitiveTexID( g_0084fb6c[0] );
			view->mVtxColor( fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7() );
			view->mBeginPrimitive( (ePrimitiveType)7 );

			view->mVtxTexCoord( g_00917d88[0].u, g_00917d88[0].v );
			width = g_00917d3c * 0.5f;
			height = g_00917d3c * 0.25f;
			view->mVtxCoord( field_0c.x - g_0084fb5c - width * 0.75f, field_0c.y - height * 0.5f, field_0c.z );
			view->mVtxTexCoord( g_00917d88[1].u, g_00917d88[0].v );
			width = g_00917d3c * 0.5f;
			height = g_00917d3c * 0.25f;
			view->mVtxCoord( field_0c.x - g_0084fb5c + width * 0.25f, field_0c.y - height * 0.5f, field_0c.z );
			view->mVtxTexCoord( g_00917d88[1].u, g_00917d88[1].v );
			width = g_00917d3c * 0.5f;
			height = g_00917d3c * 0.25f;
			view->mVtxCoord( field_0c.x - g_0084fb5c + width * 0.25f, field_0c.y + height * 0.5f, field_0c.z );
			view->mVtxTexCoord( g_00917d88[0].u, g_00917d88[1].v );
			width = g_00917d3c * 0.5f;
			height = g_00917d3c * 0.25f;
			view->mVtxCoord( field_0c.x - g_0084fb5c - width * 0.75f, field_0c.y + height * 0.5f, field_0c.z );

			view->mVtxTexCoord( g_00917d88[1].u, g_00917d88[0].v );
			width = g_00917d3c * 0.5f;
			height = g_00917d3c * 0.25f;
			view->mVtxCoord( field_0c.x + g_0084fb5c - width * 0.25f, field_0c.y - height * 0.5f, field_0c.z );
			view->mVtxTexCoord( g_00917d88[0].u, g_00917d88[0].v );
			width = g_00917d3c * 0.5f;
			height = g_00917d3c * 0.25f;
			view->mVtxCoord( field_0c.x + g_0084fb5c + width * 0.75f, field_0c.y - height * 0.5f, field_0c.z );
			view->mVtxTexCoord( g_00917d88[0].u, g_00917d88[1].v );
			width = g_00917d3c * 0.5f;
			height = g_00917d3c * 0.25f;
			view->mVtxCoord( field_0c.x + g_0084fb5c + width * 0.75f, field_0c.y + height * 0.5f, field_0c.z );
			view->mVtxTexCoord( g_00917d88[1].u, g_00917d88[1].v );
			width = g_00917d3c * 0.5f;
			height = g_00917d3c * 0.25f;
			view->mVtxCoord( field_0c.x + g_0084fb5c - width * 0.25f, field_0c.y + height * 0.5f, field_0c.z );
			view->mEndPrimitive();

			view->mEnableZTest( zTest );
			view->mSetCameraMtx( gMatrix_0092f5b8 );
		}
	}
}
