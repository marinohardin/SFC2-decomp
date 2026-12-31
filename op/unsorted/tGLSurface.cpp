#include "unsorted/tGLSurface.h"
#include "unsorted/tGLPixFmt.h"
#include "unsorted/tGLRectI.h"
#include "unsorted/tGLRgbQuad.h"
#include "unsorted/fn_004b7f9e_Rect.h"
#include <string.h>

void fn_006a1fc0(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y);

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
        return ((rgba.field_0x02 >> format.field_0004[0].field_0004) << format.field_0004[0].field_0008) |
            ((rgba.field_0x01 >> format.field_0004[1].field_0004) << format.field_0004[1].field_0008) |
            ((rgba.field_0x00 >> format.field_0004[2].field_0004) << format.field_0004[2].field_0008) |
            ((rgba.field_0x03 >> format.field_0004[3].field_0004) << format.field_0004[3].field_0008);
    }
    return 0;
}

// HYPOTHESIS: after the dword fill of the 8-bit case the original reloads the count into ecx, not
// eax. Same code: a count of its own, or a counted copy with dest += count * 4 after it. Worse: a
// second pointer for the fill (97.27%), do/while (95.42%), dest advanced before the store (95.03%).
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
            const unsigned int fill = (((((color << 8) | color) << 8) | color) << 8) | color;
            const int width = r.right - r.left;
            const int add = pitch - width;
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
            const unsigned int fill = (color << 16) | color;
            const int width = r.right - r.left;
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
            const unsigned char blue = (unsigned char) color;
            const unsigned char green = (unsigned char) (color >> 8);
            const unsigned char red = (unsigned char) (color >> 16);
            const int width = r.right - r.left;
            const int add = pitch - width * 3;
            for (int height = r.bottom - r.top; height > 0; height--)
            {
                for (int x = width; x; x--)
                {
                    dest[0] = blue;
                    dest[1] = green;
                    dest[2] = red;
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
            // The shift, not a multiply by 4, is what the fill count below is taken from.
            const int add = pitch - (width << 2);
            for (int height = r.bottom - r.top; height > 0; height--)
            {
                for (int x = width; x; x--)
                    *dest++ = color;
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

// The conversion to a 15-bit destination. The original expanded it in mCopyBits, its only caller,
// so it has no address of its own.
static inline void PAL8_To_RGB555(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y)
{
    const tGLRgbQuad* pal = source.mGetPalette();
    const int srcPitch = source.mGetPitch();
    const int destPitch = dest.mGetPitch();
    const unsigned char* srcBits = (const unsigned char*) source.mGetBitsPtr();
    unsigned char* destBits = (unsigned char*) dest.mGetBitsPtr();

    if (y)
        srcBits += y * srcPitch;
    if (x)
        srcBits += x * (source.mGetPixFmt().field_0038 >> 3);
    if (rect.top)
        destBits += rect.top * destPitch;
    if (rect.left)
        destBits += rect.left * (dest.mGetPixFmt().field_0038 >> 3);

    int height = rect.mHeight();
    while (height-- > 0)
    {
        const unsigned char* src = srcBits;
        unsigned short* dst = (unsigned short*) destBits;
        int width = rect.mWidth();
        while (width-- > 0)
        {
            const tGLRgbQuad& color = pal[*src++];
            *dst++ = (unsigned short) (((color.field_0x02 >> 3) << 10) | ((color.field_0x01 >> 3) << 5) | (color.field_0x00 >> 3));
        }
        srcBits += srcPitch;
        destBits += destPitch;
    }
}

// MATCH-ONLY: the bodies of tGLRectI::mWidth, tGLRectI::mHeight and tGLPixFmt::operator== as
// inline functions. The original inlined the members themselves in mCopyBits and mBltTrans; they
// are defined out of line for their own addresses (0x006a2220, 0x006a2240, 0x006a11f0).
static inline int InlineWidth(const tGLRectI& rect)
{
    int width = rect.right - rect.left;
    return width < 0 ? 0 : width;
}

static inline bool InlineIsEmpty(const tGLRectI& rect)
{
    return rect.left >= rect.right || rect.top >= rect.bottom;
}

static inline int InlineHeight(const tGLRectI& rect)
{
    int height = rect.bottom - rect.top;
    return height < 0 ? 0 : height;
}

static inline unsigned char InlineIsSameFormat(const tGLPixFmt& a, const tGLPixFmt& b)
{
    if (a.field_0034 == b.field_0034)
    {
        if (a.field_0034 != 10 || memcmp(a.field_0004, b.field_0004, 4 * sizeof(tGLPixFmt::tComponent)) == 0)
            return 1;
    }
    return 0;
}

// HYPOTHESIS: eax and ecx are swapped where the clipped width and height are taken. Same code: the
// emptiness test negated, height set to 0 at the top. Worse: the height clamped in place on a local
// (99.63%), or with r.bottom - r.top written twice (98.79%, but the right edge is then in eax).
// FUNCTION: STARFLEETOP 0x006a1770
unsigned char tGLSurface::mCopyBits(const tGLRectI& rect, tGLSurface* source, int x, int y)
{
    if (!source)
        return 0;

    tGLRectI r;
    ((const fn_004b7f9e_Rect*) &rect)->fn_004b99a4((fn_004b7f9e_Rect*) &r, (const fn_004b7f9e_Rect*) &mGetBounds());

    if (InlineIsEmpty(r))
        return 0;

    int width = InlineWidth(r);
    int height = InlineHeight(r);

    if (x < 0)
        return 0;
    if (y < 0)
        return 0;
    if (x + width > InlineWidth(source->mGetBounds()))
        return 0;
    if (y + height > InlineHeight(source->mGetBounds()))
        return 0;

    if (!source->mLock())
        return 0;
    if (!mLock())
    {
        source->mUnlock();
        return 0;
    }

    const tGLPixFmt& sourceFormat = source->mGetPixFmt();
    const tGLPixFmt& destFormat = mGetPixFmt();
    if (InlineIsSameFormat(sourceFormat, destFormat))
    {
        const unsigned int depth = sourceFormat.field_0038;
        const unsigned char* srcBits = (const unsigned char*) source->mGetBitsPtr();
        unsigned char* destBits = (unsigned char*) mGetBitsPtr();
        const int destPitch = mGetPitch();
        const int srcPitch = source->mGetPitch();

        if (srcBits == destBits)
        {
            srcBits += y * srcPitch + x * (depth >> 3);
            destBits += r.top * destPitch + r.left * (depth >> 3);
            const unsigned int count = width * (depth >> 3);
            while (height-- > 0)
            {
                memmove(destBits, srcBits, count);
                srcBits += srcPitch;
                destBits += destPitch;
            }
        }
        else
        {
            srcBits += y * srcPitch + x * (depth >> 3);
            destBits += r.top * destPitch + r.left * (depth >> 3);
            const unsigned int count = width * (depth >> 3);
            while (height-- > 0)
            {
                memcpy(destBits, srcBits, count);
                srcBits += srcPitch;
                destBits += destPitch;
            }
        }
    }
    else
    {
        const tGLPixFmt& from = source->mGetPixFmt();
        const tGLPixFmt& to = mGetPixFmt();
        const int fromId = from.field_0034;
        const int toId = to.field_0034;
        switch (fromId)
        {
            case 1:
                switch (toId)
                {
                    case 2:
                        PAL8_To_RGB555(r, *this, *source, x, y);
                        break;
                    case 3:
                        PAL8_To_RGB565(r, *this, *source, x, y);
                        break;
                    case 6:
                        PAL8_To_ARGB1555(r, *this, *source, x, y);
                        break;
                }
                break;

            case 2:
                switch (toId)
                {
                    case 7:
                        fn_006a1fc0(r, *this, *source, x, y);
                        break;
                }
                break;

            case 3:
                switch (toId)
                {
                    case 7:
                        RGB565_To_RGB888(r, *this, *source, x, y);
                        break;
                }
                break;

            case 6:
                switch (toId)
                {
                    case 7:
                        fn_006a1fc0(r, *this, *source, x, y);
                        break;
                }
                break;

            case 7:
                switch (toId)
                {
                    case 2:
                        RGB888_To_RGB555(r, *this, *source, x, y);
                        break;
                    case 3:
                        RGB888_To_RGB565(r, *this, *source, x, y);
                        break;
                    case 6:
                        RGB888_To_ARGB1555(r, *this, *source, x, y);
                        break;
                }
                break;
        }
    }

    mUnlock();
    source->mUnlock();
    return 1;
}

// FUNCTION: STARFLEETOP 0x006a1cd0
void PAL8_To_RGB565(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y)
{
    const tGLRgbQuad* pal = source.mGetPalette();
    const int srcPitch = source.mGetPitch();
    const int destPitch = dest.mGetPitch();
    const unsigned char* srcBits = (const unsigned char*) source.mGetBitsPtr();
    unsigned char* destBits = (unsigned char*) dest.mGetBitsPtr();

    if (y)
        srcBits += y * srcPitch;
    if (x)
        srcBits += x * (source.mGetPixFmt().field_0038 >> 3);
    if (rect.top)
        destBits += rect.top * destPitch;
    if (rect.left)
        destBits += rect.left * (dest.mGetPixFmt().field_0038 >> 3);

    // MATCH-ONLY: mHeight and mWidth written out. The original inlined both here; this unit defines
    // them out of line for their own addresses (0x006a2240, 0x006a2220).
    int height = rect.bottom - rect.top;
    height = height < 0 ? 0 : height;
    while (height-- > 0)
    {
        const unsigned char* src = srcBits;
        unsigned short* dst = (unsigned short*) destBits;
        int width = rect.right - rect.left;
        width = width < 0 ? 0 : width;
        while (width-- > 0)
        {
            const tGLRgbQuad& color = pal[*src++];
            *dst++ = (unsigned short) (((color.field_0x02 >> 3) << 11) | ((color.field_0x01 >> 2) << 5) | (color.field_0x00 >> 3));
        }
        srcBits += srcPitch;
        destBits += destPitch;
    }
}

// FUNCTION: STARFLEETOP 0x006a1e40
void PAL8_To_ARGB1555(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y)
{
    const tGLRgbQuad* pal = source.mGetPalette();
    const int srcPitch = source.mGetPitch();
    const int destPitch = dest.mGetPitch();
    const unsigned char* srcBits = (const unsigned char*) source.mGetBitsPtr();
    unsigned char* destBits = (unsigned char*) dest.mGetBitsPtr();

    if (y)
        srcBits += y * srcPitch;
    if (x)
        srcBits += x * (source.mGetPixFmt().field_0038 >> 3);
    if (rect.top)
        destBits += rect.top * destPitch;
    if (rect.left)
        destBits += rect.left * (dest.mGetPixFmt().field_0038 >> 3);

    // MATCH-ONLY: mHeight and mWidth written out, as in PAL8_To_RGB565.
    int height = rect.bottom - rect.top;
    height = height < 0 ? 0 : height;
    while (height-- > 0)
    {
        const unsigned char* src = srcBits;
        unsigned short* dst = (unsigned short*) destBits;
        int width = rect.right - rect.left;
        width = width < 0 ? 0 : width;
        while (width-- > 0)
        {
            const tGLRgbQuad& color = pal[*src++];
            *dst++ = (unsigned short) (0x8000 | ((color.field_0x02 >> 3) << 10) | ((color.field_0x01 >> 3) << 5) | (color.field_0x00 >> 3));
        }
        srcBits += srcPitch;
        destBits += destPitch;
    }
}

// HYPOTHESIS: the conversion from a 15-bit source, by its shifts.
// FUNCTION: STARFLEETOP 0x006a1fc0
void fn_006a1fc0(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y)
{
    const int srcPitch = source.mGetPitch();
    const int destPitch = dest.mGetPitch();
    const unsigned char* srcBits = (const unsigned char*) source.mGetBitsPtr();
    unsigned char* destBits = (unsigned char*) dest.mGetBitsPtr();

    if (y)
        srcBits += y * srcPitch;
    if (x)
        srcBits += x * (source.mGetPixFmt().field_0038 >> 3);
    if (rect.top)
        destBits += rect.top * destPitch;
    if (rect.left)
        destBits += rect.left * (dest.mGetPixFmt().field_0038 >> 3);

    // MATCH-ONLY: mHeight and mWidth written out, as in PAL8_To_RGB565.
    int height = rect.bottom - rect.top;
    height = height < 0 ? 0 : height;
    while (height-- > 0)
    {
        const unsigned short* src = (const unsigned short*) srcBits;
        unsigned char* dst = destBits;
        int width = rect.right - rect.left;
        width = width < 0 ? 0 : width;
        while (width-- > 0)
        {
            *dst++ = ((unsigned char) *src << 3) | 7;
            *dst++ = ((unsigned char) (*src >> 5) << 3) | 7;
            *dst++ = ((unsigned char) (*src >> 10) << 3) | 7;
            src++;
        }
        srcBits += srcPitch;
        destBits += destPitch;
    }
}

// FUNCTION: STARFLEETOP 0x006a20f0
void RGB565_To_RGB888(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y)
{
    const int srcPitch = source.mGetPitch();
    const int destPitch = dest.mGetPitch();
    const unsigned char* srcBits = (const unsigned char*) source.mGetBitsPtr();
    unsigned char* destBits = (unsigned char*) dest.mGetBitsPtr();

    if (y)
        srcBits += y * srcPitch;
    if (x)
        srcBits += x * (source.mGetPixFmt().field_0038 >> 3);
    if (rect.top)
        destBits += rect.top * destPitch;
    if (rect.left)
        destBits += rect.left * (dest.mGetPixFmt().field_0038 >> 3);

    // MATCH-ONLY: mHeight and mWidth written out, as in PAL8_To_RGB565.
    int height = rect.bottom - rect.top;
    height = height < 0 ? 0 : height;
    while (height-- > 0)
    {
        const unsigned short* src = (const unsigned short*) srcBits;
        unsigned char* dst = destBits;
        int width = rect.right - rect.left;
        width = width < 0 ? 0 : width;
        while (width-- > 0)
        {
            *dst++ = ((unsigned char) *src << 3) | 7;
            *dst++ = ((unsigned char) (*src >> 5) << 2) | 3;
            *dst++ = ((unsigned char) (*src >> 11) << 3) | 7;
            src++;
        }
        srcBits += srcPitch;
        destBits += destPitch;
    }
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

// FUNCTION: STARFLEETOP 0x006a2260
void RGB888_To_RGB555(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y)
{
    const int srcPitch = source.mGetPitch();
    const int destPitch = dest.mGetPitch();
    const unsigned char* srcBits = (const unsigned char*) source.mGetBitsPtr();
    unsigned char* destBits = (unsigned char*) dest.mGetBitsPtr();

    if (y)
        srcBits += y * srcPitch;
    if (x)
        srcBits += x * (source.mGetPixFmt().field_0038 >> 3);
    if (rect.top)
        destBits += rect.top * destPitch;
    if (rect.left)
        destBits += rect.left * (dest.mGetPixFmt().field_0038 >> 3);

    // MATCH-ONLY: mHeight and mWidth written out, as in PAL8_To_RGB565.
    int height = rect.bottom - rect.top;
    height = height < 0 ? 0 : height;
    while (height-- > 0)
    {
        const unsigned char* src = srcBits;
        unsigned short* dst = (unsigned short*) destBits;
        int width = rect.right - rect.left;
        width = width < 0 ? 0 : width;
        while (width-- > 0)
        {
            *dst++ = (unsigned short) (((src[2] >> 3) << 10) | ((src[1] >> 3) << 5) | (src[0] >> 3));
            src += 3;
        }
        srcBits += srcPitch;
        destBits += destPitch;
    }
}

// FUNCTION: STARFLEETOP 0x006a23a0
void RGB888_To_RGB565(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y)
{
    const int srcPitch = source.mGetPitch();
    const int destPitch = dest.mGetPitch();
    const unsigned char* srcBits = (const unsigned char*) source.mGetBitsPtr();
    unsigned char* destBits = (unsigned char*) dest.mGetBitsPtr();

    if (y)
        srcBits += y * srcPitch;
    if (x)
        srcBits += x * (source.mGetPixFmt().field_0038 >> 3);
    if (rect.top)
        destBits += rect.top * destPitch;
    if (rect.left)
        destBits += rect.left * (dest.mGetPixFmt().field_0038 >> 3);

    // MATCH-ONLY: mHeight and mWidth written out, as in PAL8_To_RGB565.
    int height = rect.bottom - rect.top;
    height = height < 0 ? 0 : height;
    while (height-- > 0)
    {
        const unsigned char* src = srcBits;
        unsigned short* dst = (unsigned short*) destBits;
        int width = rect.right - rect.left;
        width = width < 0 ? 0 : width;
        while (width-- > 0)
        {
            *dst++ = (unsigned short) (((src[2] >> 3) << 11) | ((src[1] >> 2) << 5) | (src[0] >> 3));
            src += 3;
        }
        srcBits += srcPitch;
        destBits += destPitch;
    }
}

// FUNCTION: STARFLEETOP 0x006a24e0
void RGB888_To_ARGB1555(const tGLRectI& rect, tGLSurface& dest, tGLSurface& source, int x, int y)
{
    const int srcPitch = source.mGetPitch();
    const int destPitch = dest.mGetPitch();
    const unsigned char* srcBits = (const unsigned char*) source.mGetBitsPtr();
    unsigned char* destBits = (unsigned char*) dest.mGetBitsPtr();

    if (y)
        srcBits += y * srcPitch;
    if (x)
        srcBits += x * (source.mGetPixFmt().field_0038 >> 3);
    if (rect.top)
        destBits += rect.top * destPitch;
    if (rect.left)
        destBits += rect.left * (dest.mGetPixFmt().field_0038 >> 3);

    // MATCH-ONLY: mHeight and mWidth written out, as in PAL8_To_RGB565.
    int height = rect.bottom - rect.top;
    height = height < 0 ? 0 : height;
    while (height-- > 0)
    {
        const unsigned char* src = srcBits;
        unsigned short* dst = (unsigned short*) destBits;
        int width = rect.right - rect.left;
        width = width < 0 ? 0 : width;
        while (width-- > 0)
        {
            *dst++ = (unsigned short) (0x8000 | ((src[2] >> 3) << 10) | ((src[1] >> 3) << 5) | (src[0] >> 3));
            src += 3;
        }
        srcBits += srcPitch;
        destBits += destPitch;
    }
}

// FUNCTION: STARFLEETOP 0x006a2620
unsigned char tGLSurface::mBltTrans(const tGLRectI& rect, tGLSurface* source, int x, int y, unsigned int transparent)
{
    // HYPOTHESIS: set to 0 here and assigned after the locks, as the pitch in mFillRect. With a
    // single definition the compiler keeps the clipped top edge in memory, not in a register.
    int destPitch = 0;
    if (!source)
        return 0;

    const tGLRectI& bounds = mGetBounds();
    tGLRectI r;
    r.left = rect.left < bounds.left ? bounds.left : rect.left;
    r.top = rect.top < bounds.top ? bounds.top : rect.top;
    r.right = rect.right > bounds.right ? bounds.right : rect.right;
    r.bottom = rect.bottom > bounds.bottom ? bounds.bottom : rect.bottom;

    if (InlineIsEmpty(r))
        return 0;

    int width = InlineWidth(r);
    int height = InlineHeight(r);

    if (x < 0)
        return 0;
    if (y < 0)
        return 0;
    if (x + width > InlineWidth(source->mGetBounds()))
        return 0;
    if (y + height > InlineHeight(source->mGetBounds()))
        return 0;

    const tGLPixFmt& sourceFormat = source->mGetPixFmt();
    const tGLPixFmt& destFormat = mGetPixFmt();
    const unsigned int depth = sourceFormat.field_0038;
    const unsigned int destDepth = destFormat.field_0038;
    if (depth != destDepth)
        return 0;

    if (!source->mLock())
        return 0;
    if (!mLock())
    {
        source->mUnlock();
        return 0;
    }

    const unsigned char* srcBits = (const unsigned char*) source->mGetBitsPtr();
    unsigned char* destBits = (unsigned char*) mGetBitsPtr();
    destPitch = mGetPitch();
    const int srcPitch = source->mGetPitch();

    if (srcBits != destBits)
    {
        srcBits += y * srcPitch + x * (depth >> 3);
        destBits += r.top * destPitch + r.left * (depth >> 3);

        switch (depth)
        {
            case 8:
            {
                while (height-- > 0)
                {
                    const unsigned char* src = srcBits;
                    for (int i = 0; i < width; i++)
                    {
                        if (*src != transparent)
                            destBits[i] = *src;
                        src++;
                    }
                    srcBits += srcPitch;
                    destBits += destPitch;
                }
                break;
            }

            case 16:
            {
                while (height-- > 0)
                {
                    const unsigned short* src = (const unsigned short*) srcBits;
                    unsigned short* dst = (unsigned short*) destBits;
                    for (int i = 0; i < width; i++)
                    {
                        if (*src != transparent)
                            *dst = *src;
                        src++;
                        dst++;
                    }
                    srcBits += srcPitch;
                    destBits += destPitch;
                }
                break;
            }

            case 24:
            {
                tGLRgbQuad rgb;
                rgb.field_0x00 = (unsigned char) transparent;
                rgb.field_0x01 = (unsigned char) (transparent >> 8);
                rgb.field_0x02 = (unsigned char) (transparent >> 16);
                while (height-- > 0)
                {
                    const unsigned char* src = srcBits;
                    unsigned char* dst = destBits;
                    for (int i = 0; i < width; i++)
                    {
                        if (src[0] != rgb.field_0x00 || src[1] != rgb.field_0x01 || src[2] != rgb.field_0x02)
                        {
                            dst[0] = src[0];
                            dst[1] = src[1];
                            dst[2] = src[2];
                        }
                        src += 3;
                        dst += 3;
                    }
                    srcBits += srcPitch;
                    destBits += destPitch;
                }
                break;
            }

            case 32:
            {
                while (height-- > 0)
                {
                    const unsigned int* src = (const unsigned int*) srcBits;
                    unsigned int* dst = (unsigned int*) destBits;
                    for (int i = 0; i < width; i++)
                    {
                        if (*src != transparent)
                            *dst = *src;
                        src++;
                        dst++;
                    }
                    srcBits += srcPitch;
                    destBits += destPitch;
                }
                break;
            }
        }
    }

    mUnlock();
    source->mUnlock();
    return 1;
}
