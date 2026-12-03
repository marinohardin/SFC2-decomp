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
    void fn_005341e8(fn_005341bc_Object a);

    float m_00;
    float m_04;
    float m_08;
    float m_0c;
    float m_10;
    float m_14;
};

// HYPOTHESIS: a pair of shorts with a member-wise assignment of its own: 0x00534283 takes the
// pair's address first and then copies each half.
class fn_00534283_Pair
{
public:
    void operator=(const fn_00534283_Pair& a)
    {
        x = a.x;
        y = a.y;
    }

    short x;
    short y;
};

// HYPOTHESIS: 128 of the six-float objects followed by four values; the symbol table gives no
// class for this constructor.
class fn_00534212_Object
{
public:
    fn_00534212_Object(long a, short b, short c, long d);
    void fn_00534283(fn_00534212_Object other);

    fn_005341bc_Object m_000[128];
    long m_c00;
    fn_00534283_Pair m_c04;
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

// HYPOTHESIS: a setter of the same six floats; the symbol table gives no class for it. It takes
// the object by value: its caller 0x00534283 copies the 24 bytes onto the stack as one block.
// FUNCTION: STARFLEETOP 0x005341e8
void fn_005341bc_Object::fn_005341e8(fn_005341bc_Object a)
{
    m_00 = a.m_00;
    m_04 = a.m_04;
    m_08 = a.m_08;
    m_0c = a.m_0c;
    m_10 = a.m_10;
    m_14 = a.m_14;
}

// FUNCTION: STARFLEETOP 0x00534212
fn_00534212_Object::fn_00534212_Object(long a, short b, short c, long d)
{
    m_c00 = a;
    m_c08 = d;
    m_c04.x = b;
    m_c04.y = c;
}

// HYPOTHESIS: copies another whole object, passed by value, into this one. The test of this is
// in the original; it may come from an inlined helper taking the array's address.
// FUNCTION: STARFLEETOP 0x00534283
void fn_00534212_Object::fn_00534283(fn_00534212_Object other)
{
    m_c00 = other.m_c00;
    if (this != 0)
    {
        for (long i = 0; i < other.m_c00; i++)
        {
            m_000[i].fn_005341e8(other.m_000[i]);
        }
    }
    m_c04 = other.m_c04;
    m_c00 = other.m_c00;
    m_c08 = other.m_c08;
}
