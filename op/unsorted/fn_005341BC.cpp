// Unit:      unsorted/fn_005341BC.cpp
// Functions: 0x005341bc to 0x00534283, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: six floats set together by a constructor (0x00534212 passes six zeros loaded on
// the x87 stack); the owning class is not known.
class fn_005341bc_Object
{
public:
    fn_005341bc_Object(float a = 0.0f, float b = 0.0f, float c = 0.0f, float d = 0.0f, float e = 0.0f, float f = 0.0f);
    void fn_005341e8(float a, float b, float c, float d, float e, float f);

    float m_00;
    float m_04;
    float m_08;
    float m_0c;
    float m_10;
    float m_14;
};

// HYPOTHESIS: 128 of the six-float objects followed by four values; the symbol table gives no
// class for this constructor.
class fn_00534212_Object
{
public:
    fn_00534212_Object(long a, short b, short c, long d);

    fn_005341bc_Object m_000[128];
    long m_c00;
    short m_c04;
    short m_c06;
    long m_c08;
};

// FUNCTION: STARFLEETOP 0x005341bc
fn_005341bc_Object::fn_005341bc_Object(float a, float b, float c, float d, float e, float f)
{
    m_00 = a;
    m_04 = b;
    m_08 = c;
    m_0c = d;
    m_10 = e;
    m_14 = f;
}

// HYPOTHESIS: a setter of the same six floats; the symbol table gives no class for it.
// FUNCTION: STARFLEETOP 0x005341e8
void fn_005341bc_Object::fn_005341e8(float a, float b, float c, float d, float e, float f)
{
    m_00 = a;
    m_04 = b;
    m_08 = c;
    m_0c = d;
    m_10 = e;
    m_14 = f;
}

// FUNCTION: STARFLEETOP 0x00534212
fn_00534212_Object::fn_00534212_Object(long a, short b, short c, long d)
{
    m_c00 = a;
    m_c08 = d;
    m_c04 = b;
    m_c06 = c;
}
