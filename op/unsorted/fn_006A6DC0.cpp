#include <windows.h>
#include "unsorted/tGLRgbQuad.h"
#include "unsorted/tDDSurface.h"

// FUNCTION: STARFLEETOP 0x006a6dc0
int tDDSurface::mRelease()
{
    if ( !field_40 )
        return 0;
    if ( field_40 == 1 )
    {
        delete this;
        return 0;
    }
    return --field_40;
}

// FUNCTION: STARFLEETOP 0x006a6de0
tDDSurface::tDDSurface()
{
    field_40 = 1;
    field_44 = 0;
    field_48[0] = 0;
    field_48[1] = 0;
    field_48[2] = 0;
    field_48[3] = 0;
    field_58 = 0;
    field_5c = 0;
    field_60 = 0;
    field_64 = 0;
    field_68 = 0;
    field_6c = 0;
    field_70 = 0;
}
