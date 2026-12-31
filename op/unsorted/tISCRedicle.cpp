// Unit:      unsorted/tISCRedicle.cpp
// Functions: 0x0049a86b to 0x0049a8c2, 3 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/fn_008cc620_object.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tISCRedicle.h"
#include "unsorted/tWinClockGlobal.h"

const float g_007a0af8 = 64.0f;
const float g_007a0afc = 10.0f;
const float g_007a0b00 = 4.0f;

extern char g_009177bc;
// HYPOTHESIS: the ISC reticle texture handle.
extern long g_0084ef80;
extern float g_0084ef7c;	// the radius on the screen
extern float g_00917728;	// the radius, at most 64
extern tMatrix gMatrix_00917730;
extern float g_00917778[4][4];	// HYPOTHESIS: the texture rectangles: left, top, right, bottom
extern float g_009177b8;	// the time in seconds at which the entity was first marked
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the reticle object at 0x00917710.
// FUNCTION: STARFLEETOP 0x0049a86b
tISCRedicle g_00917710;

// MATCH-ONLY: a pointer initialised from an address alone is filled in at link time; the
// original stores it at startup, as VC6 does when an inline function supplies the value.
static inline tTargetRedicle* fn_emit_0049a88c()
{
	return &g_00917710;
}

// MATCH-ONLY: the manifest tool reads a global's definition only when it has no parenthesis.
#define fn_emit_0049a88c_value fn_emit_0049a88c()

// HYPOTHESIS: a pointer to the reticle object; its name and type are not known.
// FUNCTION: STARFLEETOP 0x0049a88c
tTargetRedicle* g_00917708 = fn_emit_0049a88c_value;

// FUNCTION: STARFLEETOP 0x0049a897
void fn_0049a897()
{
	if( !g_009177bc )
	{
		g_0084ef80 = g_008cc620->vfunction2( "assets/textures/ISCRedicle.bmp", 1, 0, 0 );
	}
	g_009177bc = 1;
}

// MATCH-ONLY: the bar's inner corners start from x in a local; passed directly, the last vertex
// loads the vftable after the push for z instead of before it.
// FUNCTION: STARFLEETOP 0x0049a8c2
void tISCRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_0049a897();
	if( !entity || !view )
		return;
	tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
	if( !physical )
		return;

	if( physical->fID != field_08 )
	{
		field_08 = physical->fID;
		g_009177b8 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds();
	}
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
	view->mPrimitiveTexID( g_0084ef80 );
	float time = ( tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_009177b8 ) * g_007a0b00;
	if( time > 1.0f )
		time = 1.0f;
	int index = g_0091a234 ? ( g_0091a230 ? 1 : 0 ) : 3;
	float height = ( g_00917778[index][3] - g_00917778[index][1] ) * time;

	view->mVtxColor( fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7() );
	view->mBeginPrimitive( (ePrimitiveType)7 );
	view->mVtxTexCoord( g_00917778[index][0], g_00917778[index][1] );
	view->mVtxCoord( field_0c.x - g_0084ef7c, field_0c.y - g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[index][2], g_00917778[index][1] );
	float x = field_0c.x - g_0084ef7c;
	view->mVtxCoord( x + g_0084ef7c * 0.4f, field_0c.y - g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[index][2], g_00917778[index][1] + height );
	x = field_0c.x - g_0084ef7c;
	view->mVtxCoord( x + g_0084ef7c * 0.4f, field_0c.y + ( time * 2.0f - 1.0f ) * g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[index][0], g_00917778[index][1] + height );
	view->mVtxCoord( field_0c.x - g_0084ef7c, field_0c.y + ( time * 2.0f - 1.0f ) * g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[index][0], g_00917778[index][3] - height );
	view->mVtxCoord( field_0c.x + g_0084ef7c, field_0c.y + ( 1.0f - time * 2.0f ) * g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[index][2], g_00917778[index][3] - height );
	x = field_0c.x + g_0084ef7c;
	view->mVtxCoord( x - g_0084ef7c * 0.4f, field_0c.y + ( 1.0f - time * 2.0f ) * g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[index][2], g_00917778[index][3] );
	x = field_0c.x + g_0084ef7c;
	view->mVtxCoord( x - g_0084ef7c * 0.4f, field_0c.y + g_0084ef7c, field_0c.z );
	view->mVtxTexCoord( g_00917778[index][0], g_00917778[index][3] );
	view->mVtxCoord( field_0c.x + g_0084ef7c, field_0c.y + g_0084ef7c, field_0c.z );
	view->mEndPrimitive();

	if( time < 1.0f )
	{
		view->mPrimitiveTexID( 0 );
		view->mBeginPrimitive( (ePrimitiveType)1 );
		view->mVtxCoord( field_0c.x - g_0084ef7c + g_0084ef7c * 0.4f, field_0c.y + ( time * 2.0f - 1.0f ) * g_0084ef7c, field_0c.z );
		view->mVtxCoord( field_0c.x + g_0084ef7c - g_0084ef7c * 0.4f, field_0c.y + ( 1.0f - time * 2.0f ) * g_0084ef7c, field_0c.z );
		view->mEndPrimitive();
	}
	view->mEnableZTest( zTest );
	view->mSetCameraMtx( gMatrix_0092f5b8 );
}
