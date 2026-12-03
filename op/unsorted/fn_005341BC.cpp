// Unit:      unsorted/fn_005341BC.cpp
// Functions: 0x005341bc to 0x00534283, 4 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: six dwords set together by a constructor; their types and the owning class are
// not known.
class fn_005341bc_Object
{
public:
    fn_005341bc_Object(long a, long b, long c, long d, long e, long f);
    void fn_005341e8(long a, long b, long c, long d, long e, long f);

    long m_00;
    long m_04;
    long m_08;
    long m_0c;
    long m_10;
    long m_14;
};

// FUNCTION: STARFLEETOP 0x005341bc
fn_005341bc_Object::fn_005341bc_Object(long a, long b, long c, long d, long e, long f)
{
    m_00 = a;
    m_04 = b;
    m_08 = c;
    m_0c = d;
    m_10 = e;
    m_14 = f;
}

// HYPOTHESIS: a setter of the same six dwords; the symbol table gives no class for it.
// FUNCTION: STARFLEETOP 0x005341e8
void fn_005341bc_Object::fn_005341e8(long a, long b, long c, long d, long e, long f)
{
    m_00 = a;
    m_04 = b;
    m_08 = c;
    m_0c = d;
    m_10 = e;
    m_14 = f;
}
