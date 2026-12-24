// Unit:      unsorted/fn_0049A000.cpp
// Functions: 0x0049a1cf to 0x0049a2fa, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>
#include "unsorted/tEntityMgr.h"
#include "Source/entity/entity_physical.h"
#include "unsorted/tApp3dBase.h"

// The class names and their bases come from RTTI.
// HYPOTHESIS: the layout, from the two functions below only; which of the bases holds the members
// and 0x004bcaa7 is not known.
class tTargetRedicle
{
public:
	virtual void vfunction1( tEntity *aEntity, tView3D *aView, int param_3 );

	// HYPOTHESIS: returns the brightness of one colour component.
	float fn_004bcaa7();

	float field_4;	// the largest radius on the screen
	int field_8;
	tPoint3 field_c;	// the target's position on the screen
};

class tHydranBaseRedicle : public tTargetRedicle
{
};

class tHydranOutlinedRedicle : public tHydranBaseRedicle
{
public:
	virtual void vfunction1( tEntity *aEntity, tView3D *aView, int param_3 );
	virtual void vfunction2( tView3D *aView );
};

void fn_00499529();

extern tEntityMgr g_008e1060;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00917638;
// HYPOTHESIS: the smallest radius (10.0) and the largest size of the markers (64.0).
extern const float g_007a0a64;
extern const float g_007a0a60;
extern float g_0084ee64;	// the radius on the screen
// HYPOTHESIS: three targeting reticle texture handles.
extern long g_0084ee68[3];
extern tPoint2 g_00917520[32];	// the unit circle
extern float g_00917624;	// the size of the markers
extern float g_00917628[3];	// the outline's colour
extern float g_00917690[4];	// the markers' texture coordinates
extern bool g_0091a230;
extern int g_0091a234;

// FUNCTION: STARFLEETOP 0x0049a200
void tHydranOutlinedRedicle::vfunction2( tView3D *aView )
{
	int i;

	aView->mPrimitiveTexID( 0 );
	aView->mVtxColor( fn_004bcaa7() * g_00917628[0], fn_004bcaa7() * g_00917628[1], fn_004bcaa7() * g_00917628[2] );
	aView->mBeginPrimitive( (ePrimitiveType)3 );
	for( i = 0; i < 32; i++ )
		aView->mVtxCoord( g_0084ee64 * g_00917520[i].x, g_0084ee64 * g_00917520[i].y, 0.0f );
	aView->mEndPrimitive();

	aView->mBeginPrimitive( (ePrimitiveType)3 );
	for( i = 0; i < 32; i++ )
	{
		float radius = g_0084ee64 - g_00917624 * 0.15f;
		aView->mVtxCoord( radius * g_00917520[i].x, radius * g_00917520[i].y, 0.0f );
	}
	aView->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x0049a2fa
void tHydranOutlinedRedicle::vfunction1( tEntity *aEntity, tView3D *aView, int param_3 )
{
	g_0091a234 = param_3;
	fn_00499529();
	if( !aEntity || !aView )
		return;
	tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24( aEntity );
	if( !entity )
		return;

	aView->mSetCameraMtx( gMatrix_00917638 );
	aView->mSetModelMtx( gMatrix_00917638 );

	tPoint3 pos = entity->vfunction29( tPoint3( 0.0f, 0.0f, 0.0f ), false );
	gMatrix_0092f5b8.mTransform( pos );
	tPoint4 screen;
	gMatrix_0092f528.mTransform( screen, pos );
	float inv = 1.0f / screen.w;
	field_c.x = screen.x * inv;
	field_c.y = screen.y * inv;
	field_c.z = 0.0f;

	tPoint3 edge = pos + tPoint3( aEntity->vfunction14(), 0.0f, 0.0f );
	gMatrix_0092f528.mTransform( screen, edge );
	g_0084ee64 = fabs( screen.x / screen.w - field_c.x );
	if( g_0084ee64 < g_007a0a64 )
		g_0084ee64 = g_007a0a64;
	else if( g_0084ee64 > field_4 )
		g_0084ee64 = field_4;
	if( g_0084ee64 < g_007a0a60 )
		g_00917624 = g_0084ee64;
	else
		g_00917624 = g_007a0a60;

	tMatrix model;
	model.mIdentity();
	model.mTranslate( field_c.x, field_c.y, field_c.z );
	aView->mSetModelMtx( model );
	unsigned char ztest = aView->mEnableZTest( 0 );

	vfunction2( aView );

	if( g_0091a234 )
		aView->mPrimitiveTexID( g_0084ee68[g_0091a230 ? 1 : 2] );
	else
		aView->mPrimitiveTexID( g_0084ee68[0] );
	aView->mVtxColor( fn_004bcaa7(), fn_004bcaa7(), fn_004bcaa7() );
	aView->mBeginPrimitive( (ePrimitiveType)7 );
	for( int i = 0; i < 2; i++ )
	{
		int side =i ? 1 : -1;
		float size, x, y;

		aView->mVtxTexCoord( g_00917690[0], g_00917690[1] );
		size = g_00917624 * 0.6f;
		x = -( size * 0.25f );
		y = -( size * 0.125f + g_0084ee64 );
		aView->mVtxCoord( x * side, y * side, 0.0f );
		aView->mVtxTexCoord( g_00917690[2], g_00917690[1] );
		size = g_00917624 * 0.6f;
		x = -( size * 0.25f );
		y = -( size * 0.125f + g_0084ee64 );
		aView->mVtxCoord( ( x + size ) * side, y * side, 0.0f );
		aView->mVtxTexCoord( g_00917690[2], g_00917690[3] );
		size = g_00917624 * 0.6f;
		x = -( size * 0.25f );
		y = -( size * 0.125f + g_0084ee64 );
		aView->mVtxCoord( ( x + size ) * side, ( y + size ) * side, 0.0f );
		aView->mVtxTexCoord( g_00917690[0], g_00917690[3] );
		size = g_00917624 * 0.6f;
		x = -( size * 0.25f );
		y = -( size * 0.125f + g_0084ee64 );
		aView->mVtxCoord( x * side, ( y + size ) * side, 0.0f );
	}
	aView->mEndPrimitive();
	aView->mEnableZTest( ztest );
	aView->mSetCameraMtx( gMatrix_0092f5b8 );
}
