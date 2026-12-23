//	tEntity_DustCloud.cpp: tEntity_DustCloud, a dust cloud entity.

#include <math.h>
#include "unsorted/tEntity.h"
#include "unsorted/tApp3dBase.h"

float frand();

// HYPOTHESIS: a global the constructor reads as the cloud's half width; its name is not known.
extern float g_008e09b8;

// HYPOTHESIS: the destructor (0x00412304) goes straight to tEntity's (0x0040ffc9), so the base
// is tEntity, or a class between them with an inline destructor; only the members the
// constructor and destructor need are declared.
class tEntity_DustCloud : public tEntity
{
public:
	tEntity_DustCloud();
	virtual ~tEntity_DustCloud();
	virtual void vfunction4(tObject_00413ac3_arg *aObject);
	tPoint3 fPoints[128];	// HYPOTHESIS: the name; at +0x88
};

// FUNCTION: STARFLEETOP 0x00412222
tEntity_DustCloud::tEntity_DustCloud()
{
	fProperties |= 1;
	static int radius = (int)sqrt(g_008e09b8 * g_008e09b8 + g_008e09b8 * g_008e09b8);
	fRadius = radius;
	float width = g_008e09b8 * 2.0f;
	for (int i = 0; i < 128; i++)
	{
		fPoints[i].x = frand() * width - g_008e09b8;
		fPoints[i].y = frand() * width - g_008e09b8;
		fPoints[i].z = frand() * 40.0f - 20.0f;
	}
}

// FUNCTION: STARFLEETOP 0x004122e8
// FUNCTION: STARFLEETOP 0x00412304
tEntity_DustCloud::~tEntity_DustCloud()
{
}

extern tMatrix gMatrix_008e09e0;
extern long g_0092f610;

// HYPOTHESIS: returns the four corner offsets of a dust mote's quad.
tPoint2 *fn_00412146();

// FUNCTION: STARFLEETOP 0x0041230f
void tEntity_DustCloud::vfunction4(tObject_00413ac3_arg *aObject)
{
	tView3D *view = (tView3D *)aObject;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)
	tPoint3 eye;
	view->mGetCameraPosition(eye);
	eye -= fCurrPos;
	float distance = eye * eye;
	if (distance > 250000.0f)
		return;
	if (distance <= 62500.0f)
	{
		tMatrix camera = view->mGetCameraMtx();
		view->mEnableGlobalBlend(0);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		view->mSetCameraMtx(gMatrix_008e09e0);
		view->mSetModelMtx(gMatrix_008e09e0);
		view->mAlphaTestEnable(1);
		view->mVtxColor(1.0f, 1.0f, 1.0f);
		view->mPrimitiveTexID(g_0092f610);
		tPoint2 *corners = fn_00412146();
		if (view->mBeginPrimitive((ePrimitiveType)7))
		{
			for (int i = 0; i < 128; i++)
			{
				tPoint3 p = fPoints[i] + fCurrPos;
				camera.mTransform(p);
				if (p.z < 0.0f)
				{
					view->mVtxTexCoord(0.0f, 1.0f);
					view->mVtxCoord(p.x + corners[0].x, p.y + corners[0].y, p.z);
					view->mVtxTexCoord(0.0f, 0.0f);
					view->mVtxCoord(p.x + corners[1].x, p.y + corners[1].y, p.z);
					view->mVtxTexCoord(1.0f, 0.0f);
					view->mVtxCoord(p.x + corners[2].x, p.y + corners[2].y, p.z);
					view->mVtxTexCoord(1.0f, 1.0f);
					view->mVtxCoord(p.x + corners[3].x, p.y + corners[3].y, p.z);
				}
			}
			view->mEndPrimitive();
		}
		view->mAlphaTestEnable(0);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
		view->mSetCameraMtx(camera);
	}
	else
	{
		tMatrix camera = view->mGetCameraMtx();
		view->mEnableGlobalBlend(0);
		unsigned int shade = view->mSetShadeMode(3);
		unsigned int cull = view->mSetCullMode(0);
		view->mSetCameraMtx(gMatrix_008e09e0);
		view->mSetModelMtx(gMatrix_008e09e0);
		tGLRgbQuad color;
		color.field_0x00 = 0x77;
		color.field_0x01 = 0x79;
		color.field_0x02 = 0x7f;
		color.field_0x03 = 0xff;
		view->mVtxColor(color);
		view->mPrimitiveTexID(0);
		if (view->mBeginPrimitive((ePrimitiveType)0))
		{
			for (int i = 0; i < 128; i++)
			{
				tPoint3 p = fPoints[i] + fCurrPos;
				camera.mTransform(p);
				if (p.z < 0.0f)
					view->mVtxCoord(p);
			}
			view->mEndPrimitive();
		}
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
		view->mSetCameraMtx(camera);
	}
}
