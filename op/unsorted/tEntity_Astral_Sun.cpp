// Unit:      unsorted/tEntity_Astral_Sun.cpp
// Functions: 0x00410c63 to 0x00411166, 14 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tEntity_Astral_Hypermass.h"
#include "unsorted/tEntity_Astral_Sun.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tIndividualShipSystem.h"
#include "Tiger/tcrandsequence.h"

extern tEntityMgr g_008e1060;
extern tCRandomSequence g_0090be68;
extern float g_0090bee0;	// the frame's time

// HYPOTHESIS: an entity touching the hypermass: sound event 0x53 for it, then damage of 10000
// from the hypermass's direction with a random seed, through the entity's slot 26.
// FUNCTION: STARFLEETOP 0x00410cea
void tEntity_Astral_Hypermass::vfunction25(tID aID)
{
	tPhysicalEntity *entity = (tPhysicalEntity *)g_008e1060.fn_00424a24(g_008e1060.mFindID(aID));
	if (entity != NULL)
	{
		g_0084b47c->vfunction7(0x53, fID);
		unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
		tID id = fID;
		entity->vfunction27(id, g_008e1060.fn_004245e1(entity, this), 10000, seed, 0xc);
	}
}

// HYPOTHESIS: the sun's damage to an entity near it: a rate by distance, added up over the frames
// and dealt once a quarter of the rate has gathered. The limits are kept from the first call, so
// every sun uses the first one's radius.
// FUNCTION: STARFLEETOP 0x00410dc1
void tEntity_Astral_Sun::fn_00410dc1(tPhysicalEntity *aEntity)
{
	float range = fRadius + 600.0f;
	static float range1 = range * range;
	static float range2 = (range * (2.0f / 3.0f)) * (range * (2.0f / 3.0f));
	static float range3 = (range * 0.5f) * (range * 0.5f);
	static float range4 = (range * 0.4f) * (range * 0.4f);
	static float range5 = (range * (1.0f / 3.0f)) * (range * (1.0f / 3.0f));

	float rate = 0.0f;
	g_008e1060.mGetDistanceFromEntities(this, aEntity);
	unsigned seed = (g_0090be68.mQuickGet() << 16) + g_0090be68.mQuickGet() & 0x7fffffff;
	tPoint3 delta;
	delta = fCurrPos - aEntity->fCurrPos;
	float distance = delta * delta;
	if (distance < range5)
		rate = 128.0f;
	else if (distance < range4)
		rate = 64.0f;
	else if (distance < range3)
		rate = 32.0f;
	else if (distance < range2)
		rate = 16.0f;
	else if (distance < range1)
		rate = 8.0f;

	double damage = field_0x1c8 + g_0090bee0 * rate;
	field_0x1c8 = damage;
	if (damage >= rate * 0.25f && rate != 0.0f)
	{
		tID id = fID;
		aEntity->vfunction27(id, g_008e1060.fn_004245e1(aEntity, this), (int)damage + 1, seed, 0xc);
		field_0x1c8 = 0.0;
	}
}

float fn_005050e2( float value );

// MATCH-ONLY: the initial value is a macro because the manifest tool reads a global's definition
// only when its line holds no brace or parenthesis.
#define g_008e0918_VALUE { \
	{ fn_005050e2( 0.0f ), fn_005050e2( 255.0f ), fn_005050e2( 127.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 255.0f ), fn_005050e2( 255.0f ), fn_005050e2( 128.0f ) }, \
	{ fn_005050e2( 0.0f ), fn_005050e2( 127.0f ), fn_005050e2( 127.0f ), fn_005050e2( 0.0f ) }, \
	{ fn_005050e2( 128.0f ), fn_005050e2( 127.0f ), fn_005050e2( 255.0f ), fn_005050e2( 0.0f ) } }
// HYPOTHESIS: a set of texture coordinates (u, v, u, v) for each of the 4 frames in a texture, in
// cells of 128 pixels, two to a row; one initializer stores them all.
// FUNCTION: STARFLEETOP 0x00410fbb
float g_008e0918[4][4] = g_008e0918_VALUE;

#include "unsorted/fn_008cc620_object.h"

// HYPOTHESIS: the Sun textures, loaded once by the call at 0x00411171.
extern bool g_008e0958;
extern long g_0083c024;
extern long g_0083c028;
extern long g_0083c02c;
extern long g_0083c030;

// FUNCTION: STARFLEETOP 0x004110ee
void fn_004110ee()
{
	if( !g_008e0958 )
	{
		g_0083c024 = g_008cc620->vfunction2( "assets/textures/Sun 1A.bmp", 1, 0, 0 );
		g_0083c028 = g_008cc620->vfunction2( "assets/textures/Sun 1B.bmp", 1, 0, 0 );
		g_0083c02c = g_008cc620->vfunction2( "assets/textures/Sun 1C.bmp", 1, 0, 0 );
		g_0083c030 = g_008cc620->vfunction2( "assets/textures/Sun 1D.bmp", 1, 0, 0 );
	}
	g_008e0958 = true;
}

#include "unsorted/tApp3dBase.h"

extern float g_0092f61c;	// HYPOTHESIS: the effects' clock
extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_008e08c8;
extern const float g_00795f80;	// half the width of the sun

// Draws the sun as a quad that faces the camera, with one of 16 frames held in four textures.
// FUNCTION: STARFLEETOP 0x00411166
void tEntity_Astral_Sun::vfunction4(tObject_00413ac3_arg *aObject)
{
	fn_004110ee();
	tView3D *view = (tView3D *)aObject;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)
	view->mSetCameraMtx(gMatrix_008e08c8);
	view->mSetModelMtx(gMatrix_008e08c8);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int shade = view->mSetShadeMode(3);
	unsigned int cull = view->mSetCullMode(0);

	float time = g_0092f61c * 0.8f;
	time -= (int)time;
	if (time > 1.0f)
		time = 1.0f;
	int frame = (int)(time * 16.0f) & 3;
	tPoint3 pos = fCurrPos;
	gMatrix_0092f5b8.mTransform(pos);

	view->mPrimitiveTexID((&g_0083c024)[(int)(time * 4.0f)]);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_008e0918[frame][0], g_008e0918[frame][3]);
	view->mVtxCoord(pos.x - g_00795f80, pos.y - g_00795f80, pos.z);
	view->mVtxTexCoord(g_008e0918[frame][2], g_008e0918[frame][3]);
	view->mVtxCoord(pos.x + g_00795f80, pos.y - g_00795f80, pos.z);
	view->mVtxTexCoord(g_008e0918[frame][2], g_008e0918[frame][1]);
	view->mVtxCoord(pos.x + g_00795f80, pos.y + g_00795f80, pos.z);
	view->mVtxTexCoord(g_008e0918[frame][0], g_008e0918[frame][1]);
	view->mVtxCoord(pos.x - g_00795f80, pos.y + g_00795f80, pos.z);
	view->mEndPrimitive();

	view->mEnableGlobalBlend(blend);
	view->mSetCullMode(cull);
	view->mSetShadeMode(shade);
	view->mSetCameraMtx(gMatrix_0092f5b8);
}
