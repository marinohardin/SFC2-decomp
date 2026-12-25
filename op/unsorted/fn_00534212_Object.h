//	fn_00534212_Object.h: 128 six-float objects and four values, and the two classes it is made of.
// Evidence:  calls (original name unknown); 0x00530a10 makes it, unsorted/fn_005341BC.cpp builds it

#ifndef fn_00534212_Object_h
#define fn_00534212_Object_h 1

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

#endif // fn_00534212_Object_h
