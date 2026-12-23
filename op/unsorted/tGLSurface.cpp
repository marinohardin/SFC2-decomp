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

// FUNCTION: STARFLEETOP 0x006a13c0
unsigned char tGLSurface::mFillRect(unsigned int color, const tGLRectI* rect)
{
    // HYPOTHESIS: set to 0 here and assigned after the lock. With a single definition the compiler
    // multiplies a copy of the pitch by the top edge, not the top edge by the pitch as here.
    int pitch = 0;
    tGLRectI r;
    if (!rect)
    {
        r = mGetBounds();
    }
    else
    {
        const tGLRectI& bounds = mGetBounds();
        r.left = bounds.left < rect->left ? rect->left : bounds.left;
        r.top = bounds.top < rect->top ? rect->top : bounds.top;
        r.right = bounds.right > rect->right ? rect->right : bounds.right;
        r.bottom = bounds.bottom > rect->bottom ? rect->bottom : bounds.bottom;
    }

    if (r.left >= r.right || r.top >= r.bottom)
        return 0;

    if (!mLock())
        return 0;

    pitch = mGetPitch();

    switch (mGetPixFmt().field_0038)
    {
        case 8:
        {
            unsigned char* dest = (unsigned char*) mGetBitsPtr() + r.top * pitch + r.left;
            const int width = r.right - r.left;
            const int add = pitch - width;
            const unsigned int fill = (((((color << 8) | color) << 8) | color) << 8) | color;
            for (int height = r.bottom - r.top; height > 0; height--)
            {
                int run = width;
                if (run > 8)
                {
                    int count = (unsigned long) dest & 3;
                    if (count)
                    {
                        run -= count;
                        while (count--)
                            *dest++ = (unsigned char) fill;
                    }
                    for (count = run >> 2; count; count--)
                    {
                        *(unsigned int*) dest = fill;
                        dest += 4;
                    }
                    run &= 3;
                    if (run)
                    {
                        while (run--)
                            *dest++ = (unsigned char) fill;
                    }
                }
                else
                {
                    if (run)
                    {
                        unsigned char* p = dest;
                        while (run--)
                            *p++ = (unsigned char) fill;
                        dest += width;
                    }
                }
                dest += add;
            }
            break;
        }

        case 16:
        {
            unsigned short* dest = (unsigned short*) ((unsigned char*) mGetBitsPtr() + r.top * pitch + r.left * 2);
            const int width = r.right - r.left;
            const unsigned int fill = (color << 16) | color;
            const int add = pitch - width * 2;
            for (int height = r.bottom - r.top; height > 0; height--)
            {
                int run = width;
                if ((unsigned long) dest & 3)
                {
                    *dest++ = (unsigned short) fill;
                    run--;
                }
                for (int count = run >> 1; count; count--)
                {
                    *(unsigned int*) dest = fill;
                    dest += 2;
                }
                if (run & 1)
                    *dest++ = (unsigned short) fill;
                dest = (unsigned short*) ((unsigned char*) dest + add);
            }
            break;
        }

        case 24:
        {
            unsigned char* dest = (unsigned char*) mGetBitsPtr() + r.top * pitch + r.left * 3;
            const int width = r.right - r.left;
            const int add = pitch - width * 3;
            const unsigned int green = color >> 8;
            const unsigned int red = color >> 16;
            for (int height = r.bottom - r.top; height > 0; height--)
            {
                for (int x = width; x; x--)
                {
                    dest[0] = (unsigned char) color;
                    dest[1] = (unsigned char) green;
                    dest[2] = (unsigned char) red;
                    dest += 3;
                }
                dest += add;
            }
            break;
        }

        case 32:
        {
            unsigned int* dest = (unsigned int*) ((unsigned char*) mGetBitsPtr() + r.top * pitch + r.left * 4);
            const int width = r.right - r.left;
            const int add = pitch - width * 4;
            for (int height = r.bottom - r.top; height > 0; height--)
            {
                if (width)
                {
                    unsigned int* p = dest;
                    for (unsigned int count = (unsigned int) (width * 4) >> 2; count; count--)
                        *p++ = color;
                    dest += width;
                }
                dest = (unsigned int*) ((unsigned char*) dest + add);
            }
            break;
        }

        default:
            mUnlock();
            return 0;
    }

    mUnlock();
    return 1;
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
