#include <stdlib.h>
#include "Tiger/tvectormath.h"
#include "unsorted/tEntityMgr.h"
#include "unsorted/tRealitiveFlightPath.h"
#include "unsorted/fn_00527b07_Holder.h"

// HYPOTHESIS: the shared cleanup registered at exit, as at 0x005fbc4c.
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x005260ba
void fn_005260ba()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x005260cb
tMatrix g_0096ebd0;

// FUNCTION: STARFLEETOP 0x00526101
void fn_00526101()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x00526116
tMatrix g_0096ec18;

// FUNCTION: STARFLEETOP 0x00526128
fn_00526128_Type* fn_00526128_Type::fn_00526128()
{
    m4 = 0;
    m8 = 0;
    m0 = 0.0f;
    return this;
}

// HYPOTHESIS: the two paths passed in; only three dwords at +0x10 of each are read, the ones
// 0x00527b07 stores in this class.
// FUNCTION: STARFLEETOP 0x00526138
tRealitiveFlightPath::tRealitiveFlightPath(const tShipFlightPath* a, const tShipFlightPath* b, float c)
    : tShipFlightPath(c), m878(true), m888(false), m889(0.0f, 0.0f, 0.0f), m896(0)
{
    ma18 = 0.0f;
    ((fn_00527b07_Holder*)this)->fn_00527b07(a->field_10, a->field_14, a->field_18);
    m87c = b->field_10;
    m880 = b->field_14;
    m884 = b->field_18;
    tEntity* own = (tEntity*)((tEntityMgr*)&gObject_008e1060)->fn_004249d3(field_10);
    tEntity* other = (tEntity*)((tEntityMgr*)&gObject_008e1060)->fn_004249d3(m87c);
    if (own && other) {
        ma18 = own->vfunction14() + other->vfunction14();
    }
}

#include "unsorted/fn_0052635d_Type.h"









// FUNCTION: STARFLEETOP 0x00526214
tRealitiveFlightPath::tRealitiveFlightPath(const tShipFlightPath* a, tPoint3 p, float c)
    : tShipFlightPath(a->field_10, a->field_14, a->field_18, c), m878(true), m87c(-1), m889(p), m896(0)
{
    ma18 = 0.0f;
}

// HYPOTHESIS: declared as in unsorted/tRealitiveFlightPath.cpp. The words 0x0052628e pushes say that
// the first two parameters are shorts and the third is a pointer to an int.
short fn_00524c17(short a, short b, int* c);
typedef short (*fn_00524c17_Function)(short a, short b, int* c);

// FUNCTION: STARFLEETOP 0x0052628e
short tRealitiveFlightPath::fn_0052628e(float a)
{
    float start;
    int mode;
    char index = ((fn_0052635d_Type*)this)->fn_00527b1f(a, &start, 0);
    float elapsed = a - start;
    if (index != -1) {
        long id = m87c;
        short angle = fn_005263a3(a, index, id);
        mode = 2;
        if (id == m87c) {
            return ((fn_00524c17_Function)fn_00524c17)(m896, m898[index].mc + angle, &mode);
        }
        if (id == field_10) {
            short heading = field_38[index].field_1a * elapsed + field_38[index].field_c;
            return ((fn_00524c17_Function)fn_00524c17)(heading, m898[index].me + angle, &mode);
        }
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x0052635d
bool fn_0052635d_Type::fn_0052635d(float a)
{
    char first = fn_00527b1f(a, 0, 0);
    if (first != -1) {
        for (long i = first; i < m34; i++) {
            if (m89c[i][0] == 0) {
                return true;
            }
        }
    }
    return false;
}

#include "unsorted/fn_0052645c_Type.h"









// FUNCTION: STARFLEETOP 0x005263a3
short tRealitiveFlightPath::fn_005263a3(float a, unsigned char index, long id)
{
    if (a != 0.0f) {
        float distance = field_38[index].field_14 * a;
        unsigned short heading = m898[index].m4;
        float range = ((fn_0052645c_Type*)this)->fn_0052648f(a);
        if (id == field_10) {
            if (range != 0.0f) {
                return kAngle180 - (short)(Sine(heading) * distance / range) - heading;
            }
        } else if (id == m87c) {
            if (range != 0.0f) {
                return (short)(Sine(heading) * distance / range);
            }
        }
    }
    return 0;
}

// FUNCTION: STARFLEETOP 0x0052645c
float fn_0052645c_Type::fn_0052645c(float x)
{
    if (x == 0.0f) {
        return ma1c;
    }
    return fn_0052648f(x) - ma18;
}

// HYPOTHESIS: a function pointer at 0x008ac574 that stores the square root of its first argument
// through its second.
extern void (*g_p008ac574)(float, float *);

// FUNCTION: STARFLEETOP 0x0052648f
float fn_0052645c_Type::fn_0052648f(float x)
{
    tRealitiveFlightPath* path = (tRealitiveFlightPath*)this;
    float start;
    char index = ((fn_0052635d_Type*)this)->fn_00527b1f(x, &start, 0);
    if (index == -1) {
        return -1.0f;
    }
    float distance = (x - start) * path->field_38[index].field_14;
    float range = path->m898[index].m0;
    float result;
    g_p008ac574(range * range + distance * distance - Cosine(path->m898[index].m4) * range * distance * 2.0f, &result);
    return result;
}

// HYPOTHESIS: a float object holding 1000.0, the result when there is none; the original copies it
// from memory.
extern float g_007b038c;

// FUNCTION: STARFLEETOP 0x00526514
float tRealitiveFlightPath::fn_00526514(float a, short* b)
{
    float result = g_007b038c;
    float start;
    float end;
    unsigned char index = ((fn_0052635d_Type*)this)->fn_00527b1f(a, &start, &end);
    if (index == -1) {
        return g_007b038c;
    }
    while (index < field_34) {
        short angle = kAngle180 - *b;
        float offset = angle >= 0 ? fn_005266e8(field_10, index, &angle, 0) : g_007b038c;
        float time = offset + start;
        if (offset != g_007b038c && time < end && time > a) {
            result = time - a;
            break;
        }
        index++;
        if (index < field_34) {
            start = end;
            end += field_38[index].field_10;
        }
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x005265e8
float tRealitiveFlightPath::fn_005265e8(float a, short* b)
{
    float result = g_007b038c;
    float start;
    float end;
    unsigned char index = ((fn_0052635d_Type*)this)->fn_00527b1f(a, &start, &end);
    if (index == -1) {
        return g_007b038c;
    }
    while (index < field_34) {
        fn_00526128_Type* element = &m898[index];
        short heading = m896 + *b;
        int mode = element->m8;
        short angle = fn_00527417(element->mc, heading, &mode);
        float offset = angle <= kAngle180 ? fn_005266e8(m87c, index, &angle, 0) : g_007b038c;
        float time = offset + start;
        if (offset != g_007b038c && time < end && time > a) {
            result = time - a;
            break;
        }
        index++;
        if (index < field_34) {
            start = end;
            end += field_38[index].field_10;
        }
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x005266e8
float tRealitiveFlightPath::fn_005266e8(long id, unsigned char index, short* angle, long d)
{
    float result = g_007b038c;
    float range = m898[index].m0;
    short heading = m898[index].m4;
    if (*angle == 0) {
        return 0;
    }
    if (heading == 0) {
        if (field_38[index].field_14 > 0.0f) {
            result = range / field_38[index].field_14;
        }
    } else if (*angle + heading < kAngle180 && *angle >= 0 && field_38[index].field_14 != 0.0f) {
        // The original leaves both unset when the id is neither of the two.
        short a;
        short b;
        if (id == m87c) {
            a = *angle;
            b = kAngle180 - a - heading;
        } else if (id == field_10) {
            b = *angle;
            a = kAngle180 - b - heading;
        }
        result = Sine(a) * range / Sine(b) / field_38[index].field_14;
    } else {
        result = g_007b038c;
    }
    return result;
}

// FUNCTION: STARFLEETOP 0x005267d4
float tRealitiveFlightPath::fn_005267d4(float a, float b)
{
    float start;
    float end;
    float distance = b + ma18;
    unsigned char index = ((fn_0052635d_Type*)this)->fn_00527b1f(a, &start, &end);
    if (index != -1) {
        while (index < field_34) {
            float offset = fn_0052687f(a, distance, index);
            float time = offset + start;
            if (offset != g_007b038c && time >= a && time < end) {
                return time - a;
            }
            start = end;
            index++;
            end += field_38[index].field_10;
        }
    }
    return g_007b038c;
}

extern "C" double asin(double);

// HYPOTHESIS: the original keeps heading in the stack slot of the last argument and first in a
// slot of its own; here the two are the other way round, which moves three more locals.
// Tried: first declared after heading, first set to result at the top, and the index copied to an
// int (all the same as now); a first of its own in each branch (32.70%: the returns no longer merge);
// a reference to m898[index] (36.43%: the address then includes the 0x898).
// Also: first = 0.0f at the top, and the index copied to an unsigned char (both the same as now); one
// return at the end, with result set in each branch (18.61%); one variable for the first two branches
// and another for the third (the returns no longer merge).
// FUNCTION: STARFLEETOP 0x0052687f
float tRealitiveFlightPath::fn_0052687f(float a, float b, unsigned char index)
{
    float result = g_007b038c;
    float first;
    float second = result;
    if (b - 0.00001 < m898[index].m0 && m898[index].m0 < b + 0.00001) {
        return 0.0f;
    }
    short heading = m898[index].m4;
    if (heading >= 0 && heading <= 20) {
        first = (m898[index].m0 - b) / field_38[index].field_14;
        if (first >= 0.0f) {
            return first;
        }
    } else if (heading >= kAngle180 - 20 && heading <= kAngle180) {
        first = (b - m898[index].m0) / field_38[index].field_14;
        if (first >= 0.0f) {
            return first;
        }
    } else if (b > 0.00001) {
        float range = m898[index].m0;
        double ratio = Sine(heading) * range / b;
        if (ratio >= 0.0 && ratio <= 1.0) {
            double radians = asin(ratio);
            short angle = (short)(kAngle180 / kPi * (float)radians);
            short third = kAngle180 - angle - heading;
            first = Sine(third) * b / Sine(heading) / field_38[index].field_14;
            short other = angle - heading;
            if (other > 0) {
                second = Sine(other) * b / Sine(heading) / field_38[index].field_14;
            } else if (other >= 0 && other <= 22) {
                second = (m898[index].m0 - b) / field_38[index].field_14;
                if (second < 0.0f) {
                    second = g_007b038c;
                }
            } else if (other >= kAngle180 - 22 && other <= kAngle180) {
                second = (b - m898[index].m0) / field_38[index].field_14;
                if (second < 0.0f) {
                    second = g_007b038c;
                }
            }
            if (second < first && a < second) {
                return second;
            }
            if (a < first) {
                return first;
            }
            result = g_007b038c;
        }
    }
    return result;
}
