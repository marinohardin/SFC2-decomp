// Unit:      unsorted/fn_0053735B.cpp
// Functions: 0x0053735b to 0x00537399, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Tiger/tvectormath.h"

// HYPOTHESIS: a constructor (it returns this) of a class the symbol table does not name; the
// member types follow from the stores, and the bytes between them are not touched here.
class fn_0053735b_Object
{
public:
    fn_0053735b_Object();
    void fn_00537379(const float *values);
    void fn_00537399(double elapsed, const tPoint3 &velocity);

    tPoint3 m00;
    char m0c[0x0c];
    unsigned char m18;
    float m1c;
    unsigned long m20;
};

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
