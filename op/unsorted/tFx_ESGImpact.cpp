#define tvectormath_all_members	1
#include "unsorted/tFx_ESGImpact.h"
#include "unsorted/tApp3dBase.h"

void fn_004f1c94();

extern tMatrix gMatrix_0092f5b8;
extern tMatrix gMatrix_00933f00;
extern long g_00857914;		// the first of two texture handles, one after the other
extern float g_00933c00[8][8][3];	// HYPOTHESIS: 8 by 8 points of a dome, as 0x004f1c94 fills them
extern float g_00933f48[16][4];	// HYPOTHESIS: the texture corners (u, v, u, v) of the sixteen frames

// FUNCTION: STARFLEETOP 0x004f1d61
tFx_ESGImpact::tFx_ESGImpact(float a)
{
	field_38 = 0.0f;
	field_3c = a;
	fn_004f1c94();
}

// FUNCTION: STARFLEETOP 0x004f1da2
void tFx_ESGImpact::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	if (!field_0d)
		field_2c = p2;
	vfunction5();
	field_20 = p;
	field_40 = field_2c - field_20;
	float length = field_40.mLength();
	field_40.mNormalize();
	tPoint3 offset = field_40 * field_3c;
	field_40 = field_40 * length;
	field_40 = field_40 + field_20 - offset;
	field_38 = a;
}

// Draws the dome's 7 by 7 cells, two triangles each, turned to face along field_40 - field_20.
// FUNCTION: STARFLEETOP 0x004f1e81
void tFx_ESGImpact::vfunction2(void *a)
{
	tView3D *view = (tView3D *)a;	// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's)
	if (!vfunction6())
		return;

	view->mSetCameraMtx(gMatrix_0092f5b8);
	view->mSetModelMtx(gMatrix_00933f00);
	unsigned char blend = view->mEnableGlobalBlend(1);
	unsigned int cull = view->mSetCullMode(0);
	unsigned int shade = view->mSetShadeMode(5);

	tPoint3 dir = field_40 - field_20;
	float length = dir.mLength();
	dir /= length > 0.0001f ? length : 0.0001f;
	tPoint3 up(0.0f, 0.0f, 1.0f);
	tPoint3 right = up % dir;
	up = right % dir;
	right.mNormalize();
	up.mNormalize();

	tMatrix facing(right.x, up.x, dir.x, 0.0f,
		right.y, up.y, dir.y, 0.0f,
		right.z, up.z, dir.z, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
	tMatrix model = facing;
	model.mPostTranslate(field_40.x, field_40.y, field_40.z);
	view->mSetModelMtx(model);

	// The original tests the capability and then does the same thing either way.
	if (view->mGetCaps() & 0x20)
		view->mPrimitiveTexID(0);
	else
		view->mPrimitiveTexID(0);

	int frame = (int)(field_38 * 32.0f) & 0xf;
	int texture = field_38 > 0.5f ? 1 : 0;
	float du = (g_00933f48[frame][2] - g_00933f48[frame][0]) * (1.0f / 7.0f);
	float dv = (g_00933f48[frame][3] - g_00933f48[frame][1]) * (1.0f / 7.0f);
	float bright = field_38 + 0.15f;
	if (bright > 1.0f)
		bright = 1.0f;
	view->mVtxColor(bright, bright, bright);
	view->mPrimitiveTexID((&g_00857914)[texture]);
	view->mBeginPrimitive((ePrimitiveType)4);

	tPoint3 (*grid)[8] = (tPoint3 (*)[8])g_00933c00;
	float v = g_00933f48[frame][1];
	for (int i = 0; i < 7; i++)
	{
		float u = g_00933f48[frame][0];
		float v2 = v + dv;
		float u2;
		for (int j = 0; j < 7; j++, u = u2)
		{
			view->mVtxTexCoord(u, v);
			view->mVtxCoord(grid[i][j] * 10.0f);
			u2 = u + du;
			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(grid[i][j + 1] * 10.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(grid[i + 1][j] * 10.0f);

			view->mVtxTexCoord(u2, v);
			view->mVtxCoord(grid[i][j + 1] * 10.0f);
			view->mVtxTexCoord(u, v2);
			view->mVtxCoord(grid[i + 1][j] * 10.0f);
			view->mVtxTexCoord(u2, v2);
			view->mVtxCoord(grid[i + 1][j + 1] * 10.0f);
		}
		v = v2;
	}
	view->mEndPrimitive();

	view->mSetShadeMode(shade);
	view->mSetPolygonMode(10);
	view->mSetCullMode(cull);
	view->mEnableGlobalBlend(blend);
}
