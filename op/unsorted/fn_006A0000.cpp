#include <ctype.h>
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

// FUNCTION: STARFLEETOP 0x006a07d0
int tTexMgr::mNewTexBmp(const char *name)
{
    if (name && *name)
    {
        int i;
        for (i = 0; i < 0x1000; i++)
        {
            tTexMgrBmp* bmp = m0000[i];
            if (bmp)
            {
                const unsigned char* b = (const unsigned char*)name;
                const unsigned char* a = (const unsigned char*)bmp->field_08;
                int ca;
                int cb;
                do
                {
                    ca = tolower(*a++);
                    cb = tolower(*b++);
                } while (ca && ca == cb);
                int diff = ca - cb;
                if (diff == 0)
                {
                    bmp->field_144++;
                    return i + 1;
                }
            }
        }
        for (i = 0; i < 0x1000; i++)
        {
            tTexMgrBmp* bmp = m0000[i];
            if (bmp && bmp->field_144 == 0)
            {
                if (bmp->mInit(name))
                {
                    bmp->field_144++;
                    return i + 1;
                }
                return 0;
            }
        }
    }
    return 0;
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
