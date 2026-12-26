#include "unsorted/tApp3dBase.h"
#include "Tiger/tvectormath.h"

extern float g_0092f61c;
extern float g_009346ac;
extern float g_009346b0;
extern float g_009346b4;
extern tMatrix gMatrix_009346d0;
extern float g_00934718[][4];
extern float g_00934798[4];

// HYPOTHESIS: two crossed strips along the direction and a camera-facing flare.
// FUNCTION: STARFLEETOP 0x004f6fe9
void fn_004f6fe9(const tMatrix &camera, tView3D *view, tPoint3 position, tPoint3 direction)
{
	tPoint3 forward = direction;
	forward.mNormalize();
	tPoint3 up(0.0f, 0.0f, 1.0f);
	tPoint3 right = up % forward;
	up = right % forward;
	right.mNormalize();
	up.mNormalize();

	tMatrix orientation(right.x, up.x, forward.x, 0.0f,
		right.y, up.y, forward.y, 0.0f,
		right.z, up.z, forward.z, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f);
	view->mSetCameraMtx(camera);
	tMatrix model(orientation);
	model.mPostTranslate(position.x, position.y, position.z);
	view->mSetModelMtx(model);

	float time = g_0092f61c * 4.0f;
	time -= (int)time;
	int frame = (int)(time < 1.0f ? time * 8.0f : 7.0f);
	view->mVtxColor(1.0f, 1.0f, 1.0f);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_00934718[frame][0], g_00934718[frame][3]);
	view->mVtxCoord(-g_009346b4, 0.0f, -g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][0], (g_00934718[frame][1] + g_00934718[frame][3]) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, -g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][2], (g_00934718[frame][1] + g_00934718[frame][3]) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][2], g_00934718[frame][3]);
	view->mVtxCoord(-g_009346b4, 0.0f, g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][0], (g_00934718[frame][1] + g_00934718[frame][3]) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, -g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][0], g_00934718[frame][1]);
	view->mVtxCoord(g_009346b4, 0.0f, -g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][2], g_00934718[frame][1]);
	view->mVtxCoord(g_009346b4, 0.0f, g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][2], (g_00934718[frame][1] + g_00934718[frame][3]) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, g_009346b0);

	view->mVtxTexCoord(g_00934718[frame][0], g_00934718[frame][3]);
	view->mVtxCoord(0.0f, -g_009346b4, -g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][0], (g_00934718[frame][1] + g_00934718[frame][3]) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, -g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][2], (g_00934718[frame][1] + g_00934718[frame][3]) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][2], g_00934718[frame][3]);
	view->mVtxCoord(0.0f, -g_009346b4, g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][0], (g_00934718[frame][1] + g_00934718[frame][3]) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, -g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][0], g_00934718[frame][1]);
	view->mVtxCoord(0.0f, g_009346b4, -g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][2], g_00934718[frame][1]);
	view->mVtxCoord(0.0f, g_009346b4, g_009346b0);
	view->mVtxTexCoord(g_00934718[frame][2], (g_00934718[frame][1] + g_00934718[frame][3]) * 0.5f);
	view->mVtxCoord(0.0f, 0.0f, g_009346b0);
	view->mEndPrimitive();

	float offset = g_009346b0 * 0.5f;
	view->mSetCameraMtx(gMatrix_009346d0);
	view->mSetModelMtx(gMatrix_009346d0);
	tPoint3 flare = position + forward * offset;
	camera.mTransform(flare);
	view->mBeginPrimitive((ePrimitiveType)7);
	view->mVtxTexCoord(g_00934798[0], g_00934798[1]);
	view->mVtxCoord(flare.x - g_009346ac, flare.y - g_009346ac, flare.z);
	view->mVtxTexCoord(g_00934798[2], g_00934798[1]);
	view->mVtxCoord(flare.x + g_009346ac, flare.y - g_009346ac, flare.z);
	view->mVtxTexCoord(g_00934798[2], g_00934798[3]);
	view->mVtxCoord(flare.x + g_009346ac, flare.y + g_009346ac, flare.z);
	view->mVtxTexCoord(g_00934798[0], g_00934798[3]);
	view->mVtxCoord(flare.x - g_009346ac, flare.y + g_009346ac, flare.z);
	view->mEndPrimitive();
}
