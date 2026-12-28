// Unit:      unsorted/tKlingonRedicle.cpp
// Functions: 0x0049b5c9 to 0x0049b72b, 4 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include <math.h>

#include "Source/entity/entity_physical.h"
#include "unsorted/tApp3dBase.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tTargetRedicle.h"
#include "unsorted/tWinClockGlobal.h"

const float g_007a0b28 = 64.0f;
const float g_007a0b2c = 10.0f;
const float g_007a0b30 = 320.0f;
const float g_007a0b34 = 4.0f;
const float g_007a0b44 = 0.4f;

// HYPOTHESIS: three targeting reticle texture handles.
extern long g_0084eff4[3];
extern float g_0084eff0;	// the radius on the screen
extern float g_00917848;	// the size of the markers
extern tMatrix gMatrix_00917850;
// HYPOTHESIS: the texture coordinates of two opposite corners, of the three bars, of the marker
// above the entity and of the marks that move along the bars.
extern tPoint2 g_00917898[2];
extern tPoint2 g_009178b8[2];
extern tPoint2 g_009178d8[2];
extern float g_009178f8;	// the time in seconds at which the entity was first marked
extern bool g_0091a230;
extern int g_0091a234;
extern tMatrix gMatrix_0092f528;
extern tMatrix gMatrix_0092f5b8;
extern tEntityMgr g_008e1060;

void fn_0049b56a();

// HYPOTHESIS: a free function at 0x0069b0e0 returning a float on the FPU stack (a random value).
float frand();

extern float gObject_0092f61c;
extern float g_0085366c;
extern float g_007a0b38;
extern float g_007a0b3c;
extern float g_007a0b40;

// HYPOTHESIS: the pulse of fn_0049674e_object (unsorted/fn_00496000.cpp) with its level at
// +0x14; the class is not identified and the members between are not recovered.
class fn_0049b67d_object
{
public:
	fn_0049b67d_object();
	void fn_0049b67d();

	unsigned char m00;
	float m04;
	float m08;
	// HYPOTHESIS: two values the reticle's constructor sets (0x0049b5c9).
	float m0c;
	float m10;
	float m14;
};

// The class name and its base come from RTTI (vtable 0x007a0b84).
class tKlingonRedicle : public tTargetRedicle
{
public:
	tKlingonRedicle();
	virtual void fn_00498ebf( tEntity *entity, tView3D *view, int value );

	fn_0049b67d_object field_18[3];
};

// FUNCTION: STARFLEETOP 0x0049b5c9
tKlingonRedicle::tKlingonRedicle()
{
	field_18[0].m0c = 0.0f;
	field_18[0].m10 = 0.18f;
	field_18[1].m0c = 0.3f;
	field_18[1].m10 = 0.45f;
	field_18[2].m0c = 0.58f;
	field_18[2].m10 = 0.9f;
}

// HYPOTHESIS: the constructor, at 0x0049b626: fn_0049674e's, with the second draw at +0x14.
// FUNCTION: STARFLEETOP 0x0049b626
fn_0049b67d_object::fn_0049b67d_object()
{
	m00 = 0;
	m04 = 0.0f;
	float range = g_007a0b38 - g_007a0b3c;
	m14 = frand();
	float r = frand() * range;
	m08 = r + r - range;
	if( m08 > 0.0f )
		m08 += g_007a0b3c;
	else
		m08 -= g_007a0b3c;
}

// FUNCTION: STARFLEETOP 0x0049b67d
void fn_0049b67d_object::fn_0049b67d()
{
	if( gObject_0092f61c - m04 > g_007a0b40 )
	{
		m04 = gObject_0092f61c - frand() * g_007a0b40;
		m00 = !m00;
	}
	if( !m00 )
	{
		float range = g_007a0b38 - g_007a0b3c;
		m14 += ( gObject_0092f61c - g_0085366c ) * m08;
		if( m14 < 0.0f )
		{
			m14 = 0.0f;
			m08 = frand() * range;
			m08 += g_007a0b3c;
		}
		else if( m14 > 1.0f )
		{
			m14 = 1.0f;
			m08 = -( frand() * range );
			m08 -= g_007a0b3c;
		}
	}
}

// FUNCTION: STARFLEETOP 0x0049b72b
void tKlingonRedicle::fn_00498ebf( tEntity *entity, tView3D *view, int value )
{
	g_0091a234 = value;
	fn_0049b56a();
	if( entity && view )
	{
		tPhysicalEntity *physical = (tPhysicalEntity *)g_008e1060.fn_00424a24( entity );
		if( physical )
		{
			if( physical->fID != field_08 )
			{
				field_08 = physical->fID;
				g_009178f8 = tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds();
			}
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
				view->mPrimitiveTexID( g_0084eff4[g_0091a230 ? 1 : 2] );
			else
				view->mPrimitiveTexID( g_0084eff4[0] );
			view->mVtxColor( fn_004bcaa7() * g_007a0b44, fn_004bcaa7() * g_007a0b44, fn_004bcaa7() * g_007a0b44 );

			// The bars start away from the entity and close in on it.
			float phase = ( tWinClockGlobal::Instance()->GetCurrentSystemTimeInSeconds() - g_009178f8 ) * g_007a0b34;
			float offset;
			if( phase < 1.0f )
				offset = ( 1.0f - phase ) * g_007a0b30;
			else
				offset = 0.0f;

			tMatrix matrix;
			matrix.mIdentity();
			matrix.mTranslate( field_0c.x, field_0c.y, field_0c.z );
			int j;
			for( j = 0; j < 3; j++ )
				field_18[j].fn_0049b67d();

			// MATCH-ONLY: x and y built up in steps; passed directly, the arguments are pushed at other points.
			float x, y;
			for( int i = 0; i < 3; i++ )
			{
				view->mSetModelMtx( matrix );
				view->mBeginPrimitive( (ePrimitiveType)7 );
				view->mVtxTexCoord( g_00917898[0].u, g_00917898[0].v );
				y = g_0084eff0 * 0.75f;
				y += offset;
				x = g_0084eff0 * 0.85f;
				view->mVtxCoord( -x, y, 0.0f );
				view->mVtxTexCoord( g_00917898[1].u, g_00917898[0].v );
				y = g_0084eff0 * 0.75f;
				y += offset;
				view->mVtxCoord( g_0084eff0 * 0.85f, y, 0.0f );
				view->mVtxTexCoord( g_00917898[1].u, g_00917898[1].v );
				y = g_00917848 * 0.15f;
				y += g_0084eff0 * 0.75f;
				y += offset;
				view->mVtxCoord( g_0084eff0 * 0.85f, y, 0.0f );
				view->mVtxTexCoord( g_00917898[0].u, g_00917898[1].v );
				y = g_0084eff0 * 0.75f + g_00917848 * 0.15f;
				view->mVtxCoord( -( g_0084eff0 * 0.85f ), y + offset, 0.0f );
				view->mEndPrimitive();

				view->mBeginPrimitive( (ePrimitiveType)7 );
				for( j = 0; j < 3; j++ )
				{
					float extent = g_0084eff0 * 0.85f;
					float left = ( ( field_18[j].m10 - field_18[j].m0c ) * field_18[j].m14 + field_18[j].m0c ) * extent;
					left = left + left - extent;
					view->mVtxTexCoord( g_009178d8[0].u, g_009178d8[0].v );
					y = g_0084eff0 * 0.75f + offset;
					y -= g_00917848 * 0.2f;
					view->mVtxCoord( left, y + 1.0f, 0.0f );
					view->mVtxTexCoord( g_009178d8[1].u, g_009178d8[0].v );
					y = g_0084eff0 * 0.75f + offset;
					y -= g_00917848 * 0.2f;
					view->mVtxCoord( left + g_00917848 * 0.1f, y + 1.0f, 0.0f );
					view->mVtxTexCoord( g_009178d8[1].u, g_009178d8[1].v );
					y = g_0084eff0 * 0.75f + offset;
					y += 1.0f;
					x = left + g_00917848 * 0.1f;
					view->mVtxCoord( x, y, 0.0f );
					view->mVtxTexCoord( g_009178d8[0].u, g_009178d8[1].v );
					y = g_0084eff0 * 0.75f + offset;
					view->mVtxCoord( left, y + 1.0f, 0.0f );
				}
				view->mEndPrimitive();
				matrix.mRotZRadians( kPi * 0.66f );
			}

			view->mSetModelMtx( gMatrix_00917850 );
			view->mBeginPrimitive( (ePrimitiveType)7 );
			view->mVtxTexCoord( g_009178b8[0].u, g_009178b8[0].v );
			y = g_0084eff0 * 0.75f + g_00917848 * 0.25f;
			y += field_0c.y;
			view->mVtxCoord( field_0c.x - g_00917848 * 0.1f, y + offset, field_0c.z );
			view->mVtxTexCoord( g_009178b8[1].u, g_009178b8[0].v );
			y = g_0084eff0 * 0.75f + g_00917848 * 0.25f;
			y += field_0c.y;
			view->mVtxCoord( field_0c.x + g_00917848 * 0.1f, y + offset, field_0c.z );
			view->mVtxTexCoord( g_009178b8[1].u, g_009178b8[1].v );
			y = g_0084eff0 * 0.75f + g_00917848 * 0.25f;
			y += g_00917848 * 0.4f;
			view->mVtxCoord( field_0c.x + g_00917848 * 0.1f, field_0c.y + y + offset, field_0c.z );
			view->mVtxTexCoord( g_009178b8[0].u, g_009178b8[1].v );
			y = g_0084eff0 * 0.75f + g_00917848 * 0.25f;
			view->mVtxCoord( field_0c.x - g_00917848 * 0.1f, field_0c.y + ( y + g_00917848 * 0.4f ) + offset, field_0c.z );
			view->mEndPrimitive();
			view->mEnableZTest( zTest );
			view->mSetCameraMtx( gMatrix_0092f5b8 );
		}
	}
}
