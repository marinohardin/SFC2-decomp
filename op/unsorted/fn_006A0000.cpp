#include <string.h>

#include "unsorted/tSFCTexMgr.h"
#include "unsorted/tTexMgrBmp.h"

// FUNCTION: STARFLEETOP 0x006a0490
tTexMgr::tTexMgr(int param_1)
{
    m4004 = param_1;
    m4000 = fList;
    fList = this;
    memset(m0000, 0, sizeof(m0000));
    m4008 = 0;
}

// FUNCTION: STARFLEETOP 0x006a08e0
void tTexMgr::mDeleteTexBmp(int handle)
{
    int index = handle - 1;
    if (index >= 0 && index < 0x1000)
    {
        tTexMgrBmp* bmp = m0000[index];
        if (bmp && bmp->field_144)
        {
            if (--bmp->field_144 == 0)
                bmp->mDone();
        }
    }
}

// FUNCTION: STARFLEETOP 0x006a0920
tTexBmp* tTexMgr::mIDToTexBmp(int handle)
{
    int index = handle - 1;
    if (index >= 0 && index < 0x1000)
    {
        tTexMgrBmp* bmp = m0000[index];
        if (bmp && bmp->field_144)
            return bmp;
    }
    return 0;
}
