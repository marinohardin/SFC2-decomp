#include "unsorted/tHypermass.h"
#include <math.h>
#include "unsorted/tApp3dBase.h"

// FUNCTION: STARFLEETOP 0x004f930e
template<>
tHypermass<24>::tHypermass()
	: field_04(24), field_08(1.0f / 24), field_0c((float) sqrt(1152.0)),
	  field_10(field_08 * 64.0f), field_14(32.0f), field_18(0.03125f)
{
	fn_004fa6ec();
}

// FUNCTION: STARFLEETOP 0x004f935f
template<>
void tHypermass<24>::vfunction1(int *param_1)
{
	tView3D *view = (tView3D *)param_1;

	view->mBeginPrimitive((ePrimitiveType)4);
	for (int row = 0; row < field_04 - 1; row++)
	{
		for (int col = 0; col < field_04 - 1; col++)
		{
			tPoint3 p[4] =
			{
				fn_004fa526(row, col),
				fn_004fa526(row, col + 1),
				fn_004fa526(row + 1, col),
				fn_004fa526(row + 1, col + 1)
			};
			tPoint2 t[4];
			t[0] = fn_004fa58f(row, col);
			t[1] = fn_004fa58f(row, col + 1);
			t[2] = fn_004fa58f(row + 1, col);
			t[3] = fn_004fa58f(row + 1, col + 1);
			unsigned char canBlend = view->mGetCaps() & 0x20;
			tPoint3 color = fn_004fa662(-p[0].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 24 + col]);
			view->mVtxTexCoord(t[0].u, t[0].v);
			view->mVtxCoord(p[0]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 24 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 24 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 24 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 24 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[3].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 24 + col + 1]);
			view->mVtxTexCoord(t[3].u, t[3].v);
			view->mVtxCoord(p[3]);
		}
	}
	view->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x004f9794
template<>
tHypermass<28>::tHypermass()
	: field_04(28), field_08(1.0f / 28), field_0c((float) sqrt(1568.0)),
	  field_10(field_08 * 64.0f), field_14(32.0f), field_18(0.03125f)
{
	fn_004fa6ec();
}

// FUNCTION: STARFLEETOP 0x004f97e5
template<>
void tHypermass<28>::vfunction1(int *param_1)
{
	tView3D *view = (tView3D *)param_1;

	view->mBeginPrimitive((ePrimitiveType)4);
	for (int row = 0; row < field_04 - 1; row++)
	{
		for (int col = 0; col < field_04 - 1; col++)
		{
			tPoint3 p[4] =
			{
				fn_004fa526(row, col),
				fn_004fa526(row, col + 1),
				fn_004fa526(row + 1, col),
				fn_004fa526(row + 1, col + 1)
			};
			tPoint2 t[4];
			t[0] = fn_004fa58f(row, col);
			t[1] = fn_004fa58f(row, col + 1);
			t[2] = fn_004fa58f(row + 1, col);
			t[3] = fn_004fa58f(row + 1, col + 1);
			unsigned char canBlend = view->mGetCaps() & 0x20;
			tPoint3 color = fn_004fa662(-p[0].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 28 + col]);
			view->mVtxTexCoord(t[0].u, t[0].v);
			view->mVtxCoord(p[0]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 28 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 28 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 28 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 28 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[3].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 28 + col + 1]);
			view->mVtxTexCoord(t[3].u, t[3].v);
			view->mVtxCoord(p[3]);
		}
	}
	view->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x004f9c1a
template<>
tHypermass<32>::tHypermass()
	: field_04(32), field_08(1.0f / 32), field_0c((float) sqrt(2048.0)),
	  field_10(field_08 * 64.0f), field_14(32.0f), field_18(0.03125f)
{
	fn_004fa6ec();
}

// FUNCTION: STARFLEETOP 0x004f9c6b
template<>
void tHypermass<32>::vfunction1(int *param_1)
{
	tView3D *view = (tView3D *)param_1;

	view->mBeginPrimitive((ePrimitiveType)4);
	for (int row = 0; row < field_04 - 1; row++)
	{
		for (int col = 0; col < field_04 - 1; col++)
		{
			tPoint3 p[4] =
			{
				fn_004fa526(row, col),
				fn_004fa526(row, col + 1),
				fn_004fa526(row + 1, col),
				fn_004fa526(row + 1, col + 1)
			};
			tPoint2 t[4];
			t[0] = fn_004fa58f(row, col);
			t[1] = fn_004fa58f(row, col + 1);
			t[2] = fn_004fa58f(row + 1, col);
			t[3] = fn_004fa58f(row + 1, col + 1);
			unsigned char canBlend = view->mGetCaps() & 0x20;
			tPoint3 color = fn_004fa662(-p[0].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 32 + col]);
			view->mVtxTexCoord(t[0].u, t[0].v);
			view->mVtxCoord(p[0]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 32 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 32 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 32 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 32 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[3].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 32 + col + 1]);
			view->mVtxTexCoord(t[3].u, t[3].v);
			view->mVtxCoord(p[3]);
		}
	}
	view->mEndPrimitive();
}
