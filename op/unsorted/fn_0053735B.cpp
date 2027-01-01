// Unit:      unsorted/fn_0053735B.cpp
// Functions: 0x0053735b to 0x00537399, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

#include "unsorted/fn_0053735b_Object.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose destructor is the shared empty body;
// the global and its initializer are not known.
// FUNCTION: STARFLEETOP 0x00537338
void fn_00537338() { atexit(fn_004bd431); }

// HYPOTHESIS: the identity matrix at 0x00c32208, its constructor's default mode.
// FUNCTION: STARFLEETOP 0x00537349
tMatrix g_00c32208;





// FUNCTION: STARFLEETOP 0x0053735b
fn_0053735b_Object::fn_0053735b_Object()
{
    m20 = 0;
    m18 = 1;
    m00.x = 0.0f;
    m00.y = 0.0f;
    m00.z = 0.0f;
    m1c = 0.0f;
}

// HYPOTHESIS: a member of the same class as the constructor above (same unit, same offsets 0x00
// to 0x1c); the argument is taken to point at three floats.
// FUNCTION: STARFLEETOP 0x00537379
void fn_0053735b_Object::fn_00537379(const float *values)
{
    m00.x = values[0];
    m00.y = values[1];
    m00.z = values[2];
    m18 = 0;
    m1c = 0.0f;
}

// HYPOTHESIS: a member of the same class (offsets 0x00 and 0x18 to 0x20, passed this as the point).
// FUNCTION: STARFLEETOP 0x00537399
void fn_0053735b_Object::fn_00537399(double elapsed, const tPoint3 &velocity)
{
    if (m18 == 0) {
        m1c += elapsed;
        // Adding the magic constant leaves the rounded value in the low word.
        float round = m1c * 10.0f + 12582912.0f;
        m20 = *(short *)&round;
        if (m20 >= 0x18)
            m18 = 1;
        else
            m00 += velocity * (float)elapsed;
    }
}
