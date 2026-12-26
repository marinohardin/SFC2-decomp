// Unit:      unsorted/fn_006B2000.cpp
// Functions: 0x006b20d0 to 0x006b2520, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define TGLPIXFMT_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: the destructor is the copy in unsorted/tSfcApp3d.cpp (0x0040b4bf)
#include "unsorted/tGDISurface.h"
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

// MATCH-ONLY: a setter inlined through a reference keeps the stores before it in place, as in
// tSysMemSurf.cpp
static inline void SetRectI( tGLRectI &rect, int left, int top, int right, int bottom )
{
	rect.left = left;
	rect.top = top;
	rect.right = right;
	rect.bottom = bottom;
}

// For the palette format, keeps a memory context and a copy of the bitmap's colour table.
// FUNCTION: STARFLEETOP 0x006b2520
tGDISurface::tGDISurface( HBITMAP bitmap, const tGLPixFmt &format, unsigned int width, unsigned int height, long pitch, void *bits )
	: field_0018( format )
{
	field_0004 = 1;
	SetRectI( field_0008, 0, 0, width, height );
	field_0054 = 0;
	field_0058 = bits;
	field_005c = pitch;
	field_0060 = bitmap;
	field_0064 = NULL;
	field_0068 = NULL;

	// MATCH-ONLY: reading the id through a reference keeps the stores above before it, as in
	// tSysMemSurf::mSetSurfaceDesc (0x006a2b20)
	const tGLPixFmt &pixFmt = field_0018;
	if ( pixFmt.field_0034 == 1 )
	{
		field_0064 = new tGLRgbQuad[256];
		if ( field_0064 != NULL )
		{
			HWND desktop = GetDesktopWindow();
			HDC dc = GetDC( desktop );
			field_0068 = CreateCompatibleDC( dc );
			ReleaseDC( desktop, dc );

			if ( field_0068 != NULL )
			{
				RGBQUAD colorTable[256];

				HGDIOBJ old = SelectObject( field_0068, field_0060 );
				GetDIBColorTable( field_0068, 0, 256, colorTable );
				SelectObject( field_0068, old );

				for ( int i = 0; i < 256; i++ )
				{
					field_0064[i].field_0x00 = colorTable[i].rgbBlue;
					field_0064[i].field_0x01 = colorTable[i].rgbGreen;
					field_0064[i].field_0x02 = colorTable[i].rgbRed;
					field_0064[i].field_0x03 = 0xff;
				}
			}
		}
	}
}
