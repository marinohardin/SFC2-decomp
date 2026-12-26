//	tFontDraw.h: tFontDraw, which draws text into a surface's pixels (Tiger/tfontDraw.cpp).

#ifndef tFontDraw_h
#define tFontDraw_h 1

#include "Tiger/tUniFont.h"
#include "unsorted/tGLRectI.h"

// HYPOTHESIS: a class of static drawing helpers.
class tFontDraw
{
public:
    static void mDrawString(unsigned int bits, long pitch, void* base, const tGLRectI& clip, int x, int y, unsigned int color, const unsigned short* text, tUniFont& font, tGLRectI* outRect, unsigned char draw, int count);
    enum eFontDrawFmt
    {
        eLeft,
        eCenter,
        eRight,
        eJustify
    };
    static void mDrawString(unsigned int bits, long pitch, void* base, const tGLRectI& clip, int x, int y, unsigned int color, const unsigned short* text, tUniFont& font, int width, eFontDrawFmt fmt, tGLRectI* outRect, unsigned char draw, int count);
    static void* mDrawGlyphClipped(const tGLRectI& clip, int x, int y, unsigned int color, unsigned int bits, long pitch, void* dest, const tCharInfo& info);
};

#endif // tFontDraw_h
