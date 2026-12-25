// Unit:      unsorted/fn_00529000.cpp

#include "unsorted/tObject_0096eca8.h"
#include "unsorted/tRealitiveFlightPath.h"
#include "unsorted/fn_0052645c_Type.h"
#include "unsorted/fn_0052635d_Type.h"

// FUNCTION: STARFLEETOP 0x00529416
short tObject_0096eca8::fn_00529416(float param_1, int param_2, int *param_3)
{
    tRealitiveFlightPath *path = fn_00528b17(param_3, param_2);
    if (path && param_1 < field_0x0)
        return path->fn_0052628e(param_1);
    return 0;
}

// FUNCTION: STARFLEETOP 0x0052944d
float tObject_0096eca8::fn_0052944d(float param_1, int *param_2)
{
    tRealitiveFlightPath *path = fn_00528b17(param_2, -1);
    if (path && param_1 < field_0x0)
        return ((fn_0052645c_Type*)path)->fn_0052645c(param_1);
    return 0.0f;
}

// FUNCTION: STARFLEETOP 0x00529485
float tObject_0096eca8::fn_00529485(float &aValue, const tObject_00528a11 &aSelector)
{
    tRealitiveFlightPath *path = fn_00528b17((int *)&aSelector, -1);
    if (path)
        return path->fn_00527570(aValue);
    return 0.0f;
}

// FUNCTION: STARFLEETOP 0x005294aa
void tObject_0096eca8::fn_005294aa(float &aTime, float &aDistance, const tObject_00528a11 &aSelector)
{
    tRealitiveFlightPath *path = fn_00528b17((int *)&aSelector, -1);
    if (path)
        path->fn_00527437(aTime, aDistance);
    else {
        aDistance = 0.0f;
        aTime = 0.0f;
    }
}

// FUNCTION: STARFLEETOP 0x005294dc
bool tObject_0096eca8::fn_005294dc(float aTime, int aID, const tObject_00528a11 &aSelector)
{
    tRealitiveFlightPath *path = fn_00528b17((int *)&aSelector, aID);
    if (path && aTime < field_0x0)
        return ((fn_0052635d_Type*)path)->fn_0052635d(aTime);
    return false;
}

// FUNCTION: STARFLEETOP 0x00529512
float tObject_0096eca8::fn_00529512(float aTime, const short &aAngle, int aID, const tObject_00528a11 &aSelector)
{
    tRealitiveFlightPath *path = fn_00528b17((int *)&aSelector, aID);
    if (path && aTime < field_0x0)
        return path->fn_005265e8(aTime, (short *)&aAngle);
    return 0.0f;
}

// FUNCTION: STARFLEETOP 0x0052954f
float tObject_0096eca8::fn_0052954f(float param_1, float param_2, int *param_3)
{
    tRealitiveFlightPath *path = fn_00528b17(param_3, -1);
    if (path && param_1 < field_0x0)
        return path->fn_005267d4(param_1, param_2);
    return 0.0f;
}
