#include "unsorted/tGLSurface.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLRgbQuad.h"

// FUNCTION: STARFLEETOP 0x006a12a0
unsigned long tGLSurface::mRGBToNative(const tGLRgbQuad& rgba)
{
    const tGLPixFmt& format = mGetPixFmt();

    if (format.field_0034 == 1)
    {
        const tGLRgbQuad* palette = mGetPalette();
        if (palette)
        {
            unsigned long bestChoice = 0;
            unsigned long bestDistance = 3 * 256 * 256 + 1;
            for (unsigned long i = 0; i < 256; i++, palette++)
            {
                int red = rgba.field_0x02 - palette->field_0x02;
                int green = rgba.field_0x01 - palette->field_0x01;
                int blue = rgba.field_0x00 - palette->field_0x00;
                // The blue difference is added twice, not squared, in the original.
                unsigned long distance = red * red + green * green + blue + blue;
                if (distance < bestDistance)
                {
                    bestDistance = distance;
                    bestChoice = i;
                }
            }
            return bestChoice;
        }
    }
    else if (format.field_0034 >= 2 && format.field_0034 <= 10)
    {
        return ((rgba.field_0x02 >> format.field_0004.field_0004) << format.field_0004.field_0008) |
            ((rgba.field_0x01 >> format.field_0010.field_0004) << format.field_0010.field_0008) |
            ((rgba.field_0x00 >> format.field_001c.field_0004) << format.field_001c.field_0008) |
            ((rgba.field_0x03 >> format.field_0028.field_0004) << format.field_0028.field_0008);
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x006a2220
int tGLRectI::mWidth() const
{
    int width = right - left;
    return width < 0 ? 0 : width;
}

// FUNCTION: STARFLEETOP 0x006a2240
int tGLRectI::mHeight() const
{
    int height = bottom - top;
    return height < 0 ? 0 : height;
}
