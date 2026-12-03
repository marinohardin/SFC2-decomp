// Unit:      unsorted/fn_0053735B.cpp
// Functions: 0x0053735b to 0x00537399, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a constructor (it returns this) of a class the symbol table does not name; the
// member types follow from the stores, and the bytes between them are not touched here.
class fn_0053735b_Object
{
public:
    fn_0053735b_Object();
    void fn_00537379(const float *values);

    float m00;
    float m04;
    float m08;
    char m0c[0x0c];
    unsigned char m18;
    float m1c;
    long m20;
};

// FUNCTION: STARFLEETOP 0x0053735b
fn_0053735b_Object::fn_0053735b_Object()
{
    m20 = 0;
    m18 = 1;
    m00 = 0.0f;
    m04 = 0.0f;
    m08 = 0.0f;
    m1c = 0.0f;
}

// HYPOTHESIS: a member of the same class as the constructor above (same unit, same offsets 0x00
// to 0x1c); the argument is taken to point at three floats.
// FUNCTION: STARFLEETOP 0x00537379
void fn_0053735b_Object::fn_00537379(const float *values)
{
    m00 = values[0];
    m04 = values[1];
    m08 = values[2];
    m18 = 0;
    m1c = 0.0f;
}
