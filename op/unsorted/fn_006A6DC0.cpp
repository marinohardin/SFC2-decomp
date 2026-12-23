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
