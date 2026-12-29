#include "unsorted/tFx_Transporter.h"
#include "unsorted/tApp3dBase.h"

extern float g_0092f61c;
extern tMatrix gMatrix_0092f5b8;
extern tMatrix g_00967a00;
extern const float g_007aac90; // 0.25f
tPoint3 fn_00507f5d(tPoint3 color);

// The lower bound is read at 0x007aac94 (1.0f), beside the transporter's vftable.
extern const float g_007aac94;

extern const float g_007aac88;
extern const float g_007aac8c;
float frand();			// unsorted/fn_0069B000.cpp
void fn_00507903();		// unsorted/fn_0050786E.cpp

// FUNCTION: STARFLEETOP 0x0050790b
tFx_Transporter::tFx_Transporter(float a)
{
	field_0e = 1;
	fn_00507903();
	field_980 = a;
	field_984 = g_0092f61c;
	field_988.mSet(0.0f, 0.0f, 0.0f);
	field_994.mSet(0.0f, 0.0f, 0.0f);
	field_9a4 = 0.0f;
	for (int i = 0; i < 100; i++)
	{
		field_20[i].offset.x = frand() * g_007aac88 * 2.0f - g_007aac88;
		field_20[i].offset.y = frand() * g_007aac88 * 2.0f - g_007aac88;
		field_20[i].offset.z = frand() * g_007aac88 * 2.0f - g_007aac88;
		field_20[i].color.x = 1.0f - frand() * (1.0f - g_007aac8c);
		field_20[i].color.y = 1.0f - frand() * (1.0f - g_007aac8c);
		field_20[i].color.z = 1.0f - frand() * (1.0f - g_007aac8c);
	}
}

// FUNCTION: STARFLEETOP 0x00507a26
void tFx_Transporter::vfunction12(const tPoint3 &p, const tPoint3 &p2, float a)
{
	vfunction5();
	field_988 = p;
	field_994 = p2;
	field_9a4 = a;
	tPoint3 delta = field_994 - field_988;
	field_9a0 = delta.mLength();
	field_10 = delta.mLength() * 0.5f;
	field_14 = (field_988 + field_994) * 0.5f;
	if (g_007aac94 > field_10)
		field_10 = g_007aac94;
}

// FUNCTION: STARFLEETOP 0x00507aea
void tFx_Transporter::vfunction16(tView3D *view, int index)
{
	float t = (g_0092f61c - field_984) / field_980;
	if (t > 1.0f)
		return;

	float weight;
	float fraction = index * 0.01f;
	float peak = t * 100.0f;
	if (index > peak)
		weight = 1.0f - (index - peak) / (100.0f - peak + 0.001f);
	else
		weight = index / (peak + 0.001f);

	tPoint3 delta = field_994 - field_988;
	tPoint3 point = delta * fraction + field_988 + field_20[index].offset;
	point.z += Sine((tAngle)(fraction * 4096.0f)) * (field_9a0 * 0.1f + g_007aac94);
	gMatrix_0092f5b8.mTransform(point);

	tPoint3 color;
	if (t > 0.5f)
		color = field_20[index].color * (1.0f - t) * weight;
	else
		color = field_20[index].color * t * weight;
	// The first call's return value is discarded at 0x00507aea.
	fn_00507f5d(color);
	tPoint3 center = fn_00507f5d(color * 1.5f);
	tPoint3 edge = color * 0.5f;
	view->mBeginPrimitive((ePrimitiveType)4);

	view->mVtxColor(center.x, center.y, center.z);
	view->mVtxCoord(point.x, point.y, point.z);
	view->mVtxColor(edge.x, edge.y, edge.z);
	view->mVtxCoord(point.x - g_007aac90, point.y, point.z);
	view->mVtxCoord(point.x, point.y - g_007aac90, point.z);

	view->mVtxColor(center.x, center.y, center.z);
	view->mVtxCoord(point.x, point.y, point.z);
	view->mVtxColor(edge.x, edge.y, edge.z);
	view->mVtxCoord(point.x + g_007aac90, point.y, point.z);
	view->mVtxCoord(point.x, point.y - g_007aac90, point.z);

	view->mVtxColor(center.x, center.y, center.z);
	view->mVtxCoord(point.x, point.y, point.z);
	view->mVtxColor(edge.x, edge.y, edge.z);
	view->mVtxCoord(point.x - g_007aac90, point.y, point.z);
	view->mVtxCoord(point.x, point.y + g_007aac90, point.z);

	view->mVtxColor(center.x, center.y, center.z);
	view->mVtxCoord(point.x, point.y, point.z);
	view->mVtxColor(edge.x, edge.y, edge.z);
	view->mVtxCoord(point.x + g_007aac90, point.y, point.z);
	view->mVtxCoord(point.x, point.y + g_007aac90, point.z);

	view->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x00507f5d
// HYPOTHESIS: the point passed by value holds the three color components.
tPoint3 fn_00507f5d(tPoint3 color)
{
	if (color.x > 1.0f)
		color.x = 1.0f;
	if (color.y > 1.0f)
		color.y = 1.0f;
	if (color.z > 1.0f)
		color.z = 1.0f;
	return color;
}

// FUNCTION: STARFLEETOP 0x00507fab
void tFx_Transporter::vfunction2(void *a)
{
	if (vfunction6())
	{
		// HYPOTHESIS: the matrix setters and primitive calls identify a tView3D.
		tView3D *view = (tView3D *)a;
		view->mSetCameraMtx(g_00967a00);
		view->mSetModelMtx(g_00967a00);
		unsigned char blend = view->mEnableGlobalBlend(1);
		unsigned int shade = view->mSetShadeMode(5);
		unsigned int cull = view->mSetCullMode(0);
		unsigned char lighting = view->mEnableLighting(1);
		view->mPrimitiveTexID(0);

		for (int i = 0; i < 100; ++i)
			vfunction16(view, i);

		view->mEnableLighting(lighting);
		view->mEnableGlobalBlend(blend);
		view->mSetCullMode(cull);
		view->mSetShadeMode(shade);
		view->mSetCameraMtx(gMatrix_0092f5b8);
	}
}
