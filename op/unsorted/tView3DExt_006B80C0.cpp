#define tView3DExt_vertex_unions   // MATCH-ONLY: the whole vertex record (tView3DExt.h)
#include "dmp3d/dx6/d3denum.h"
#include <ddraw.h>
#include "unsorted/tView3DExt.h"

extern D3DEnum_DriverInfo *g_pFirstDriver;    // 0x00c7c624

// Marks each device that has a mode at the desktop's depth. The devices and modes are not
// declared as types (see d3denum.h).
// FUNCTION: STARFLEETOP 0x006b80c0
void RefreshListForDesktopCompatibility()
{
	LPDIRECTDRAW pDD;
	if (SUCCEEDED(DirectDrawCreate(0, &pDD, 0)))
	{
		DDSURFACEDESC ddsd;
		ddsd.dwSize = sizeof(ddsd);
		pDD->GetDisplayMode(&ddsd);
		pDD->Release();
		DWORD bitCount = ddsd.ddpfPixelFormat.dwRGBBitCount;

		for (D3DEnum_DriverInfo *driver = g_pFirstDriver; driver != 0; driver = driver->field_0x368)
		{
			for (char *device = driver->field_0x364; device != 0; device = *(char **)(device + 0x14c))
			{
				*(int *)(device + 0x13c) = 0;

				for (char *mode = *(char **)(device + 0x148); mode != 0; mode = *(char **)(mode + 0xa4))
				{
					if (*(DWORD *)(mode + 0x54) == bitCount)
						*(int *)(device + 0x13c) = 1;
				}
			}
		}
	}
}

// FUNCTION: STARFLEETOP 0x006b8160
D3DEnum_DriverInfo *D3DEnum_GetFirstDriver()
{
	return g_pFirstDriver;
}

// HYPOTHESIS: a global matrix at 0x00c7c638; its name is not known.
// FUNCTION: STARFLEETOP 0x006b8170
tMatrix g_00c7c638;

// FUNCTION: STARFLEETOP 0x006b8190
int tView3DExt::mClip( int count, unsigned int flags )
{
	int outLeft = 0;
	int outRight = 0;
	int outTop = 0;
	int outBottom = 0;
	int outFront = 0;
	int outBack = 0;
	const float minX = fClipMin.x;
	const float minY = fClipMin.y;
	const float maxX = fClipMax.x;
	const float maxY = fClipMax.y;
	unsigned short *index = field_0x14;
	unsigned int polyClipFlags = 0;

	for (int i = 0; i < count; i++)
	{
		tPolyVtx &vtx = mVtxCache[index[i]];
		unsigned int clipFlags = vtx.field_0x00 & 0x7e00;

		if (!(vtx.field_0x00 & 0x100))
		{
			float w = vtx.field_0x04.w;

			if (vtx.field_0x04.z < -w)
			{
				clipFlags |= 0x2000;
				outFront++;
			}
			if (vtx.field_0x04.z > w)
			{
				clipFlags |= 0x4000;
				outBack++;
			}
			if (vtx.field_0x04.x < w * minX)
			{
				clipFlags |= 0x200;
				outLeft++;
			}
			if (vtx.field_0x04.x > w * maxX)
			{
				clipFlags |= 0x400;
				outRight++;
			}
			if (vtx.field_0x04.y < w * minY)
			{
				clipFlags |= 0x800;
				outTop++;
			}
			if (vtx.field_0x04.y > w * maxY)
			{
				clipFlags |= 0x1000;
				outBottom++;
			}
			vtx.field_0x00 |= clipFlags | 0x100;
		}
		else
		{
			if (clipFlags & 0x2000)
				outFront++;
			if (clipFlags & 0x4000)
				outBack++;
			if (clipFlags & 0x200)
				outLeft++;
			if (clipFlags & 0x400)
				outRight++;
			if (clipFlags & 0x800)
				outTop++;
			if (clipFlags & 0x1000)
				outBottom++;
		}
		polyClipFlags |= clipFlags;
	}

	polyClipFlags &= ~0x100;
	if (polyClipFlags == 0)
		return count;

	if (outLeft == count || outRight == count || outTop == count ||
		outBottom == count || outFront == count || outBack == count)
		return 0;

	field_0x10 = 0;
	int clippedCount = count;

	if (polyClipFlags & 0x200)
		clippedCount = mClipToPlane(clippedCount, flags, 0x200, 0, minX);
	if (polyClipFlags & 0x800)
		clippedCount = mClipToPlane(clippedCount, flags, 0x800, 1, minY);
	if (polyClipFlags & 0x400)
		clippedCount = mClipToPlane(clippedCount, flags, 0x400, 0, maxX);
	if (polyClipFlags & 0x1000)
		clippedCount = mClipToPlane(clippedCount, flags, 0x1000, 1, maxY);
	if (polyClipFlags & 0x2000)
		clippedCount = mClipToPlane(clippedCount, flags, 0x2000, 2, -1.0f);
	if (polyClipFlags & 0x4000)
		clippedCount = mClipToPlane(clippedCount, flags, 0x4000, 2, 1.0f);

	return clippedCount;
}

// HYPOTHESIS: the exe holds these five tests four times over in 0x006b8450 and in 0x006b88a0,
// dead ones included, so they were an inline function or a macro there. Its name is not known.
static inline void fn_006b88a0_UpdateClipFlags( tView3DExt::tPolyVtx &vtx, unsigned int clipFlags )
{
	float w = vtx.field_0x04.w;

	if ((clipFlags & 0x800) && vtx.field_0x04.y < w * tView3DExt::fClipMin.y)
		vtx.field_0x00 |= 0x800;
	if ((clipFlags & 0x400) && vtx.field_0x04.x > w * tView3DExt::fClipMax.x)
		vtx.field_0x00 |= 0x400;
	if ((clipFlags & 0x1000) && vtx.field_0x04.y > w * tView3DExt::fClipMax.y)
		vtx.field_0x00 |= 0x1000;
	if ((clipFlags & 0x2000) && vtx.field_0x04.z < -w)
		vtx.field_0x00 |= 0x2000;
	if ((clipFlags & 0x4000) && vtx.field_0x04.z > w)
		vtx.field_0x00 |= 0x4000;
}

// HYPOTHESIS: 0x006b8450 masks a copy of the outcode in each case, as an inline function's
// parameter would be. Its name is not known.
static inline void fn_006b8450_UpdateMasked( tView3DExt::tPolyVtx &vtx, unsigned int clipFlags, unsigned int mask )
{
	clipFlags &= mask;
	if (clipFlags)
		fn_006b88a0_UpdateClipFlags(vtx, clipFlags);
}

// Clips the indexed polygon against one plane. Each edge that crosses it adds a vertex among the
// spare entries, with its outcode computed for the planes still to come. The indices are replaced
// by those of the clipped polygon. Returns their count.
// FUNCTION: STARFLEETOP 0x006b8450
int tView3DExt::mClipToPlane( int count, unsigned int flags, unsigned int bit, unsigned int axis, float plane )
{
	unsigned short clipped[48];
	int clippedCount = 0;
	unsigned short *index = field_0x14;
	unsigned short *end = index + count;
	tPolyVtx *cur = &mVtxCache[*index];
	tPolyVtx *prev = &mVtxCache[end[-1]];
	unsigned short *dest = clipped;

	while (index < end)
	{
		if ((prev->field_0x00 ^ cur->field_0x00) & bit)
		{
			clippedCount++;
			*dest++ = mVtxCacheSize + field_0x10;
			tPolyVtx *out = &mVtxCacheEnd[field_0x10++];

			float prevDist = prev->field_0x04_array[axis] - plane * prev->field_0x04.w;
			float curDist = cur->field_0x04_array[axis] - plane * cur->field_0x04.w;
			float t = prevDist / (prevDist - curDist);

			out->field_0x04.x = prev->field_0x04.x + (cur->field_0x04.x - prev->field_0x04.x) * t;
			out->field_0x04.y = prev->field_0x04.y + (cur->field_0x04.y - prev->field_0x04.y) * t;
			out->field_0x04.z = prev->field_0x04.z + (cur->field_0x04.z - prev->field_0x04.z) * t;
			out->field_0x04.w = prev->field_0x04.w + (cur->field_0x04.w - prev->field_0x04.w) * t;

			if (flags & 1)
			{
				out->field_0x2c = prev->field_0x2c + (cur->field_0x2c - prev->field_0x2c) * t;
				out->field_0x30 = prev->field_0x30 + (cur->field_0x30 - prev->field_0x30) * t;
			}

			if (flags & 2)
			{
				out->field_0x34.x = prev->field_0x34.x + (cur->field_0x34.x - prev->field_0x34.x) * t;
				out->field_0x34.y = prev->field_0x34.y + (cur->field_0x34.y - prev->field_0x34.y) * t;
				out->field_0x34.z = prev->field_0x34.z + (cur->field_0x34.z - prev->field_0x34.z) * t;
			}
			else
				out->field_0x34 = cur->field_0x34;

			unsigned int edgeFlags = (prev->field_0x00 | cur->field_0x00) & ~bit;
			out->field_0x00 = 0;

			switch (bit)
			{
				case 0x200:
					fn_006b8450_UpdateMasked(*out, edgeFlags, 0x7c00);
					break;

				case 0x800:
					fn_006b8450_UpdateMasked(*out, edgeFlags, 0x7400);
					break;

				case 0x400:
					fn_006b8450_UpdateMasked(*out, edgeFlags, 0x7000);
					break;

				case 0x1000:
					fn_006b8450_UpdateMasked(*out, edgeFlags, 0x6000);
					break;
			}
		}

		if (!(cur->field_0x00 & bit))
		{
			*dest++ = *index;
			clippedCount++;
		}

		index++;
		prev = cur;
		cur = &mVtxCache[*index];
	}

	for (int i = 0; i < clippedCount; i++)
		field_0x14[i] = clipped[i];

	return clippedCount;
}

// Moves the end of the line that lies outside the plane onto it. The moved end's outcode is
// computed again for the planes still to come. Returns 0 when both ends are outside one plane.
// FUNCTION: STARFLEETOP 0x006b88a0
unsigned char tView3DExt::mClipLineToPlane( tPolyVtx *a, tPolyVtx *b, unsigned int flags, unsigned int bit, unsigned int axis, float plane )
{
	tPolyVtx *in;
	tPolyVtx *out;

	if (a->field_0x00 & bit)
	{
		if (b->field_0x00 & bit)
			return 0;
		in = b;
		out = a;
	}
	else if (b->field_0x00 & bit)
	{
		in = a;
		out = b;
	}
	else
		return 1;

	float outDist = out->field_0x04_array[axis] - plane * out->field_0x04.w;
	float inDist = in->field_0x04_array[axis] - plane * in->field_0x04.w;
	float t = outDist / (outDist - inDist);

	out->field_0x04.x += (in->field_0x04.x - out->field_0x04.x) * t;
	out->field_0x04.y += (in->field_0x04.y - out->field_0x04.y) * t;
	out->field_0x04.z += (in->field_0x04.z - out->field_0x04.z) * t;
	out->field_0x04.w += (in->field_0x04.w - out->field_0x04.w) * t;

	if (flags & 1)
	{
		out->field_0x2c += (in->field_0x2c - out->field_0x2c) * t;
		out->field_0x30 += (in->field_0x30 - out->field_0x30) * t;
	}

	out->field_0x34.x += (in->field_0x34.x - out->field_0x34.x) * t;
	out->field_0x34.y += (in->field_0x34.y - out->field_0x34.y) * t;
	out->field_0x34.z += (in->field_0x34.z - out->field_0x34.z) * t;

	unsigned int clipFlags = (out->field_0x00 | in->field_0x00) & ~bit;
	out->field_0x00 = 0;

	switch (bit)
	{
		case 0x200:
			clipFlags &= 0x7c00;
			if (clipFlags)
				fn_006b88a0_UpdateClipFlags(*out, clipFlags);
			break;

		case 0x800:
			clipFlags &= 0x7400;
			if (clipFlags)
				fn_006b88a0_UpdateClipFlags(*out, clipFlags);
			break;

		case 0x400:
			clipFlags &= 0x7000;
			if (clipFlags)
				fn_006b88a0_UpdateClipFlags(*out, clipFlags);
			break;

		case 0x1000:
			clipFlags &= 0x6000;
			if (clipFlags)
				fn_006b88a0_UpdateClipFlags(*out, clipFlags);
			break;
	}

	return (a->field_0x00 & b->field_0x00 & 0x7e00) ? false : true;
}

// Clips the line between the first two indexed vertices. An end that has to move is copied to
// the spare entries first. Returns 0 when nothing of the line is left.
// FUNCTION: STARFLEETOP 0x006b8c30
unsigned char tView3DExt::mClipLine( unsigned int flags )
{
	const float minX = fClipMin.x;
	const float minY = fClipMin.y;
	const float maxX = fClipMax.x;
	const float maxY = fClipMax.y;
	tPolyVtx &vtx0 = mVtxCache[field_0x14[0]];
	tPolyVtx &vtx1 = mVtxCache[field_0x14[1]];

	for (int i = 0; i < 2; i++)
	{
		tPolyVtx &vtx = (i == 0) ? vtx0 : vtx1;
		unsigned int clipFlags = vtx.field_0x00 & 0x7e00;

		if (!(vtx.field_0x00 & 0x100))
		{
			float w = vtx.field_0x04.w;

			if (vtx.field_0x04.z < -w)
				clipFlags |= 0x2000;
			if (vtx.field_0x04.z > w)
				clipFlags |= 0x4000;
			if (vtx.field_0x04.x < w * minX)
				clipFlags |= 0x200;
			if (vtx.field_0x04.x > w * maxX)
				clipFlags |= 0x400;
			if (vtx.field_0x04.y < w * minY)
				clipFlags |= 0x800;
			if (vtx.field_0x04.y > w * maxY)
				clipFlags |= 0x1000;
			vtx.field_0x00 |= clipFlags | 0x100;
		}
	}

	if (vtx0.field_0x00 & vtx1.field_0x00 & 0x7e00)
		return 0;

	tPolyVtx *a;
	tPolyVtx *b;

	if (vtx0.field_0x00 & 0x7e00)
	{
		field_0x14[0] = mVtxCacheSize;
		a = &mVtxCacheEnd[0];
		*a = vtx0;
	}
	else
		a = &vtx0;

	if (vtx1.field_0x00 & 0x7e00)
	{
		field_0x14[1] = mVtxCacheSize + 1;
		b = &mVtxCacheEnd[1];
		*b = vtx1;
	}
	else
		b = &vtx1;

	if (((a->field_0x00 | b->field_0x00) & 0x200) && !mClipLineToPlane(a, b, flags, 0x200, 0, minX))
		return 0;
	if (((a->field_0x00 | b->field_0x00) & 0x800) && !mClipLineToPlane(a, b, flags, 0x800, 1, minY))
		return 0;
	if (((a->field_0x00 | b->field_0x00) & 0x400) && !mClipLineToPlane(a, b, flags, 0x400, 0, maxX))
		return 0;
	if (((a->field_0x00 | b->field_0x00) & 0x1000) && !mClipLineToPlane(a, b, flags, 0x1000, 1, maxY))
		return 0;
	if (((a->field_0x00 | b->field_0x00) & 0x2000) && !mClipLineToPlane(a, b, flags, 0x2000, 2, -1.0f))
		return 0;
	if (((a->field_0x00 | b->field_0x00) & 0x4000) && !mClipLineToPlane(a, b, flags, 0x4000, 2, 1.0f))
		return 0;

	return 1;
}
