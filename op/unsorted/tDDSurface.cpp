#include <windows.h>
#include "unsorted/tDDSurface.h"

// FUNCTION: STARFLEETOP 0x006a7040
unsigned char tDDSurface::mIsLost()
{
    if ( !field_58 )
        return 1;
    return field_58->IsLost() != DD_OK;
}

// FUNCTION: STARFLEETOP 0x006a7060
unsigned char tDDSurface::mRestore()
{
    if ( !field_58 )
        return 1;
    return field_58->Restore() == DD_OK;
}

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
