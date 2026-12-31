// Unit:      unsorted/tRomulanRedicle.cpp
// Functions: 0x004a47fe to 0x004a4889, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tTargetRedicle.h"
#include "unsorted/tWinClockGlobal.h"

// The class name and its base come from RTTI (vftable 0x007a0f1c with one slot).
class tRomulanRedicle : public tTargetRedicle
{
public:
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );
};

extern const float g_007a0f00 = 64.0f;
const float g_007a0f04 = 10.0f;
const float g_007a0f08 = 320.0f;
const float g_007a0f0c = 4.0f;

extern float g_0084fb5c;	// the radius on the screen
extern char g_00917d9c;
// HYPOTHESIS: three handles for the Romulan targeting textures.
extern long g_0084fb60[3];
extern float g_00917d30[3];	// the frame's colour
extern float g_00917d3c;	// the radius, at most 64
extern tMatrix gMatrix_00917d40;
extern tPoint2 g_00917d88[2];	// HYPOTHESIS: the texture coordinates of two opposite corners of a marker
extern float g_00917d98;	// the time in seconds at which the entity was first marked
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the empire's reticle, a global object; its name is not known.
// FUNCTION: STARFLEETOP 0x004a47fe
tRomulanRedicle g_00917d08;

// MATCH-ONLY: a pointer initialised from an address alone is filled in at link time; the
// original stores it at startup, as VC6 does when an inline function supplies the value.
static inline tTargetRedicle* fn_emit_004a481f()
{
	return &g_00917d08;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_004a481f_value fn_emit_004a481f()

// HYPOTHESIS: a pointer to the reticle object; its name and type are not known.
// FUNCTION: STARFLEETOP 0x004a481f
tTargetRedicle* g_00917d00 = fn_emit_004a481f_value;

// FUNCTION: STARFLEETOP 0x004a482a
void fn_004a482a()
{
	if ( !g_00917d9c )
	{
		g_0084fb60[0] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles.bmp", 1, 0, 0 );
		g_0084fb60[1] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise1.bmp", 1, 0, 0 );
		g_0084fb60[2] = g_008cc620->vfunction2( "assets/textures/TargetingRedicles-noise2.bmp", 1, 0, 0 );
	}
	g_00917d9c = 1;
}

// FUNCTION: STARFLEETOP 0x004a4889
void tRomulanRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_004a482a();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
			if( physical->fID != field_08 )
			{
				field_08 = physical->fID;
				g_00917d98 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds();
			}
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

			// The frame closes in from this distance during the first quarter of a second.
			float offset, width, height, border;
			float time = ( tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_00917d98 ) * g_007a0f0c;
			if( time < 1.0f )
				offset = ( 1.0f - time ) * g_007a0f08;
			else
				offset = 0.0f;

			view->mBeginPrimitive( (ePrimitiveType)7 );

			view->mVtxColor( fn_004bcaa7() * g_00917d30[0], fn_004bcaa7() * g_00917d30[1], fn_004bcaa7() * g_00917d30[2] );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - border - offset, field_0c.y - height - border - offset, field_0c.z );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + width + border + offset, field_0c.y - height - border - offset, field_0c.z );
			view->mVtxColor( fn_004bcaa7() * g_00917d30[0] * 0.25f, fn_004bcaa7() * g_00917d30[1] * 0.25f, fn_004bcaa7() * g_00917d30[2] * 0.25f );
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + width + offset, field_0c.y - height - offset, field_0c.z );
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - offset, field_0c.y - height - offset, field_0c.z );

			view->mVtxColor( fn_004bcaa7() * g_00917d30[0], fn_004bcaa7() * g_00917d30[1], fn_004bcaa7() * g_00917d30[2] );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - border - offset, field_0c.y - height - border - offset, field_0c.z );
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - offset, field_0c.y - height - offset, field_0c.z );
			view->mVtxColor( fn_004bcaa7() * g_00917d30[0] * 0.25f, fn_004bcaa7() * g_00917d30[1] * 0.25f, fn_004bcaa7() * g_00917d30[2] * 0.25f );
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - offset, field_0c.y + height + offset, field_0c.z );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - border - offset, field_0c.y + height + border + offset, field_0c.z );

			view->mVtxColor( fn_004bcaa7() * g_00917d30[0], fn_004bcaa7() * g_00917d30[1], fn_004bcaa7() * g_00917d30[2] );
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + width + offset, field_0c.y - height, field_0c.z );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 1.1f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + width + border + offset, field_0c.y - height - border - offset, field_0c.z );
			view->mVtxColor( fn_004bcaa7() * g_00917d30[0] * 0.25f, fn_004bcaa7() * g_00917d30[1] * 0.25f, fn_004bcaa7() * g_00917d30[2] * 0.25f );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + width + border + offset, field_0c.y + height + border + offset, field_0c.z );
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + width + offset, field_0c.y + height + offset, field_0c.z );

			view->mVtxColor( fn_004bcaa7() * g_00917d30[0], fn_004bcaa7() * g_00917d30[1], fn_004bcaa7() * g_00917d30[2] );
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - offset, field_0c.y + height + offset, field_0c.z );
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + width + offset, field_0c.y + height + offset, field_0c.z );
			view->mVtxColor( fn_004bcaa7() * g_00917d30[0] * 0.25f, fn_004bcaa7() * g_00917d30[1] * 0.25f, fn_004bcaa7() * g_00917d30[2] * 0.25f );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x + width + border + offset, field_0c.y + height + border + offset, field_0c.z );
			border = g_00917d3c * 0.08f;
			width = g_0084fb5c * 0.9f;
			height = g_0084fb5c * 0.5f;
			view->mVtxCoord( field_0c.x - width - border - offset, field_0c.y + height + border + offset, field_0c.z );
			view->mEndPrimitive();

			if( g_0091a234 )
				view->mPrimitiveTexID( g_0084fb60[g_0091a230 ? 1 : 0] );
			else
				view->mPrimitiveTexID( g_0084fb60[0] );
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
