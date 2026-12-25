// Unit:      unsorted/fn_006B2000.cpp
// Functions: 0x006b20d0 to 0x006b2520, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/tSWView3D.h"
#include "unsorted/tTexInfo.h"

// Makes the texture of a handle (1 to 0x1000), or gives the one it has a new size and palette.
// Only the 8-bit palette format, with both sides a power of two.
// FUNCTION: STARFLEETOP 0x006b2280
tGLSurface *tSWView3D::mCreateTexture(long handle, const tGLPixFmt &format, unsigned long width, unsigned long height, const tGLRgbQuad *palette)
{
	if (handle <= 0 || handle > 0x1000)
		return 0;
	int id = format.field_0034;
	if (id != 1 || !palette)
		return 0;
	if (!width || (width & (width - 1)) || !height || (height & (height - 1)))
		return 0;

	tTexInfo *texture = field_1f6c[handle - 1];
	if (!texture) {
		texture = new tTexInfo;
		if (!texture)
			return 0;
		field_1f6c[handle - 1] = texture;
	}
	if (!texture->mSetProperties(width, height, palette)) {
		field_1f6c[handle - 1] = 0;
		delete texture;
		texture = 0;
	}
	return texture;
}

// The texture of a handle (1 to 0x1000), or none.
// FUNCTION: STARFLEETOP 0x006b2500
tGLSurface *tSWView3D::mGetTexture(long handle)
{
	if (handle <= 0 || handle > 0x1000)
		return 0;
	return field_1f6c[handle - 1];
}
