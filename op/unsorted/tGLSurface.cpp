#include "unsorted/tGLRectI.h"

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
