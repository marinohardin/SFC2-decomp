#include <ctype.h>
#include <string.h>

#include "Tiger/tclock.h"
#include "unsorted/fn_00c7c120_Object.h"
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

// HYPOTHESIS: an inlined helper with no address of its own; the name is descriptive. mPause's
// second part lookup keeps its exception temporary in a stack slot of its own, which the same
// statements written directly in mPause do not give.
inline double UpdateRunningTime(tFrameTimer *timer)
{
    if (timer->field_10 == 0.0)
        timer->field_10 = aClockPart->mGetMicroseconds();
    double now = aClockPart->mGetMicroseconds();
    double elapsed = now - timer->field_10;
    timer->field_10 = now;
    timer->field_18 += elapsed;
    return timer->field_18;
}

// FUNCTION: STARFLEETOP 0x006a09d0
void tFrameTimer::mPause(unsigned char param_1)
{
    if (param_1)
    {
        if (field_00 == 0)
        {
            field_08 = UpdateRunningTime(this);
        }
        field_00++;
    }
    else
    {
        if (--field_00 == 0)
        {
            field_10 = aClockPart->mGetMicroseconds();
            field_18 = field_08;
        }
    }
}
