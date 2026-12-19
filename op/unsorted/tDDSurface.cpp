#include <windows.h>
#include "unsorted/tDDSurface.h"

// FUNCTION: STARFLEETOP 0x006a7080
const tGLRgbQuad* tDDSurface::mGetPalette()
{
    return field_70;
}

// FUNCTION: STARFLEETOP 0x006a78f0
int tDDSurface::mAddRef()
{
    return ++field_40;
}

// FUNCTION: STARFLEETOP 0x006a7910
unsigned char tDDSurface::mIsVideoMemory()
{
    return field_44;
}
