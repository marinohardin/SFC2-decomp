#include "unsorted/tObject_0040ce21.h"

// The effect class built here is in unsorted/tFx_Hypermass.h; empty lines keep the line numbers.
#include "unsorted/tFx_Hypermass.h"







// FUNCTION: STARFLEETOP 0x004f851f
// HYPOTHESIS: a factory that builds a hypermass effect and, once, a report object.
tFx_Hypermass *fn_004f851f()
{
	static tObject_0040ce21 report("Holy Space Anomolies Batman");
	return new tFx_Hypermass;
}

// The exit destructor of `report`, which the compiler writes; claimed by its symbol.
// FUNCTION: STARFLEETOP 0x004f857b _$E2

#include "unsorted/tHypermass.h"
#include <math.h>

// FUNCTION: STARFLEETOP 0x004f857c
template<>
tHypermass<12>::tHypermass()
	: field_04(12), field_08(1.0f / 12), field_0c((float) sqrt(288.0)),
	  field_10(field_08 * 64.0f), field_14(32.0f), field_18(0.03125f)
{
	fn_004fa6ec();
}

#include "unsorted/tApp3dBase.h"

// Draws the grid as two triangles per cell; the last row and column are left out.
// HYPOTHESIS: the argument is the 3D view (the slots called are tView3D's).
// FUNCTION: STARFLEETOP 0x004f85cd
template<>
void tHypermass<12>::vfunction1(int *param_1)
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
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 12 + col]);
			view->mVtxTexCoord(t[0].u, t[0].v);
			view->mVtxCoord(p[0]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 12 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 12 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 12 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 12 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[3].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 12 + col + 1]);
			view->mVtxTexCoord(t[3].u, t[3].v);
			view->mVtxCoord(p[3]);
		}
	}
	view->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x004f8a02
template<>
tHypermass<16>::tHypermass()
	: field_04(16), field_08(1.0f / 16), field_0c((float) sqrt(512.0)),
	  field_10(field_08 * 64.0f), field_14(32.0f), field_18(0.03125f)
{
	fn_004fa6ec();
}

// FUNCTION: STARFLEETOP 0x004f8a53
template<>
void tHypermass<16>::vfunction1(int *param_1)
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
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 16 + col]);
			view->mVtxTexCoord(t[0].u, t[0].v);
			view->mVtxCoord(p[0]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 16 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 16 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 16 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 16 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[3].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 16 + col + 1]);
			view->mVtxTexCoord(t[3].u, t[3].v);
			view->mVtxCoord(p[3]);
		}
	}
	view->mEndPrimitive();
}

// FUNCTION: STARFLEETOP 0x004f8e88
template<>
tHypermass<20>::tHypermass()
	: field_04(20), field_08(1.0f / 20), field_0c((float) sqrt(800.0)),
	  field_10(field_08 * 64.0f), field_14(32.0f), field_18(0.03125f)
{
	fn_004fa6ec();
}

// FUNCTION: STARFLEETOP 0x004f8ed9
template<>
void tHypermass<20>::vfunction1(int *param_1)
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
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 20 + col]);
			view->mVtxTexCoord(t[0].u, t[0].v);
			view->mVtxCoord(p[0]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 20 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 20 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[1].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[row * 20 + col + 1]);
			view->mVtxTexCoord(t[1].u, t[1].v);
			view->mVtxCoord(p[1]);

			color = fn_004fa662(-p[2].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 20 + col]);
			view->mVtxTexCoord(t[2].u, t[2].v);
			view->mVtxCoord(p[2]);

			color = fn_004fa662(-p[3].z, canBlend);
			view->mVtxColor(color.x, color.y, color.z);
			view->mVtxNormal(*(const tPoint3 *)field_1c[(row + 1) * 20 + col + 1]);
			view->mVtxTexCoord(t[3].u, t[3].v);
			view->mVtxCoord(p[3]);
		}
	}
	view->mEndPrimitive();
}
