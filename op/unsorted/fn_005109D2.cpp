// HYPOTHESIS: a 20-byte value type (five dwords) with an equality test; class unknown.
struct fn_005109d2_Value {
    int m00;
    int m04;
    int m08;
    int m0c;
    int m10;
    bool fn_005109d2(const fn_005109d2_Value* other) const;
};

// FUNCTION: STARFLEETOP 0x005109d2
bool fn_005109d2_Value::fn_005109d2(const fn_005109d2_Value* other) const
{
    if (m00 == other->m00 && m04 == other->m04 && m08 == other->m08 && m0c == other->m0c && m10 == other->m10)
        return true;
    return false;
}

#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tApplication.h"

// HYPOTHESIS: the 0xc-byte list object whose destructor is 0x005d6a72 (original class unknown).
class fn_005d6a72_list {
public:
    ~fn_005d6a72_list();
    int m00;
    int m04;
    int m08;
};

// HYPOTHESIS: a class derived from that list that owns a vector of pointers at +0xc.
class fn_00510a50_object : public fn_005d6a72_list {
public:
    ~fn_00510a50_object();
    fn_005717f7_vector m0c;
};

// FUNCTION: STARFLEETOP 0x00510a50
fn_00510a50_object::~fn_00510a50_object()
{
}

// HYPOTHESIS: class of 0x00510a85; only the members this function touches are known.
class fn_00510a85_object {
public:
    char fn_00510e00();
    char fn_00510e08(int param_1);
    char fn_00510e29(int param_1);
    char fn_00510e4a(int param_1);
    bool fn_00510e75(int param_1);
    void fn_00510c00(int param);
    void fn_00510a85(int param);
    bool fn_00510e82();
    bool fn_00510ebb();
    bool fn_00510ee6();
    int pad00[1];
    fn_005d6a72_list* m04;
    int pad08[6];
    int m20;
};

// FUNCTION: STARFLEETOP 0x00510a85
void fn_00510a85_object::fn_00510a85(int param)
{
    if (!fn_00510e00() && m20 != 0)
        fn_00510c00(param);
}

// HYPOTHESIS: class of 0x00510af7; only the members this function touches are known.
class fn_00510af7_object {
public:
    void fn_00510d8f();
    void fn_00510af7();
    int pad00[8];
    int m20;
};

// FUNCTION: STARFLEETOP 0x00510af7
void fn_00510af7_object::fn_00510af7()
{
    fn_00510d8f();
    m20 = g_p008cc580->vfunction5("Sound", "voice", 0);
}

// HYPOTHESIS: a sub-object at +0xc of the 0x00510b1b class, one dword wide.
class fn_00511007_object {
public:
    void fn_00511007(int param);
    int m00;
    int m04;
};

// HYPOTHESIS: class of 0x00510b1b; only the members this function touches are known.
class fn_00510b1b_object {
public:
    void fn_004adc89(); // HYPOTHESIS: the call passes this in ecx; which class owns 0x004adc89 is unknown
    void fn_00510b46();
    void fn_00510b1b();
    int pad00[3];
    fn_00511007_object m0c;
    int m14;
    int pad18[2];
    int m20;
};

// FUNCTION: STARFLEETOP 0x00510b1b
void fn_00510b1b_object::fn_00510b1b()
{
    g_p008cc580->vfunction6("Sound", "voice", m20);
    fn_004adc89();
    fn_00510b46();
}

// FUNCTION: STARFLEETOP 0x00510b46
void fn_00510b1b_object::fn_00510b46()
{
    m0c.fn_00511007(m14);
}

// FUNCTION: STARFLEETOP 0x00510e00
char fn_00510a85_object::fn_00510e00()
{
    return (unsigned int)pad08[0] >= 4;
}

// FUNCTION: STARFLEETOP 0x00510e08
char fn_00510a85_object::fn_00510e08(int param_1)
{
    if (param_1 == 0x1b || param_1 == 0x1c || param_1 == 0x1d || param_1 == 0x1e)
        return 1;
    return 0;
}

// FUNCTION: STARFLEETOP 0x00510e29
char fn_00510a85_object::fn_00510e29(int param_1)
{
    if (param_1 == 0x22 || param_1 == 0x23 || param_1 == 0x24 || param_1 == 0x25)
        return 1;
    return 0;
}

// FUNCTION: STARFLEETOP 0x00510e4a
char fn_00510a85_object::fn_00510e4a(int param_1)
{
    if (param_1 == 0x28 || param_1 == 0x29 || param_1 == 0x2a || param_1 == 0x2b || param_1 == 0x2c || param_1 == 0x2d)
        return 1;
    return 0;
}

// FUNCTION: STARFLEETOP 0x00510e75
bool fn_00510a85_object::fn_00510e75(int param_1)
{
    return param_1 == 0x11;
}

// FUNCTION: STARFLEETOP 0x00510e82
bool fn_00510a85_object::fn_00510e82()
{
    // HYPOTHESIS: m04 is a circular list head; nodes share the 0xc-byte list shape (next, prev, value).
    for (fn_005d6a72_list* p = (fn_005d6a72_list*)m04->m00; p != m04; p = (fn_005d6a72_list*)p->m00) {
        if (fn_00510e08(p->m08) || fn_00510e29(p->m08))
            return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x00510ebb
bool fn_00510a85_object::fn_00510ebb()
{
    for (fn_005d6a72_list* p = (fn_005d6a72_list*)m04->m00; p != m04; p = (fn_005d6a72_list*)p->m00) {
        if (fn_00510e4a(p->m08))
            return true;
    }
    return false;
}

// FUNCTION: STARFLEETOP 0x00510ee6
bool fn_00510a85_object::fn_00510ee6()
{
    for (fn_005d6a72_list* p = (fn_005d6a72_list*)m04->m00; p != m04; p = (fn_005d6a72_list*)p->m00) {
        if (fn_00510e75(p->m08))
            return true;
    }
    return false;
}

// HYPOTHESIS: a 24-byte record (six dwords) kept in a vector at +0x10/+0x14 of the 0x00510f11 class.
struct fn_00510f11_record {
    int m00;
    int m04;
    int m08;
    int m0c;
    int m10;
    int m14;
};

// HYPOTHESIS: class of 0x00510f11; only the members this function touches are known.
class fn_00510f11_object {
public:
    int fn_00510f11(int param_1, int param_2);
    int pad00[4];
    fn_00510f11_record* m10;
    fn_00510f11_record* m14;
};

// FUNCTION: STARFLEETOP 0x00510f11
int fn_00510f11_object::fn_00510f11(int param_1, int param_2)
{
    for (fn_00510f11_record* p = m10; p != m14; p++) {
        fn_00510f11_record rec = *p;
        if (rec.m04 == param_1 && rec.m00 == param_2)
            return rec.m0c;
    }
    return -1;
}

// HYPOTHESIS: class of 0x00510f8a; a list head pointer at +4 and an element count at +8.
class fn_00510f8a_object {
public:
    void fn_00510f8a();
    void fn_00510fad();
    int pad00[1];
    fn_005d6a72_list* m04;
    int m08;
};

// FUNCTION: STARFLEETOP 0x00510f8a
void fn_00510f8a_object::fn_00510f8a()
{
    int* node = (int*)m04->m00;
    *(int*)node[1] = *node;
    *(int*)(*node + 4) = node[1];
    delete node;
    m08--;
}

// HYPOTHESIS: a member of the 0x00510f8a list class (same head and count members);
// each node is next, previous, then the 20-byte value at +8.
// FUNCTION: STARFLEETOP 0x00510fad
void fn_00510f8a_object::fn_00510fad()
{
    int* head = (int*)m04;
    int* first = (int*)*head;
    if (first != head) {
        int* node;
        while ((node = (int*)*first) != head) {
            if (((fn_005109d2_Value*)(first + 2))->fn_005109d2((fn_005109d2_Value*)(node + 2))) {
                *(int*)node[1] = *node;
                *(int*)(*node + 4) = node[1];
                delete node;
                m08--;
            } else {
                first = node;
            }
        }
    }
}

// HYPOTHESIS: the object held at +8 of the 0x00510ff6 class; only the callee is known.
class fn_00511048_object;
void __stdcall fn_00511048(fn_00511048_object* object, int param_1, int param_2);

// HYPOTHESIS: class of 0x00510ff6; only the members this function touches are known.
class fn_00510ff6_object {
public:
    void fn_00510ff6(int param_1);
    int pad00[2];
    fn_00511048_object* m08;
};

// FUNCTION: STARFLEETOP 0x00510ff6
void fn_00510ff6_object::fn_00510ff6(int param_1)
{
    fn_00511048(m08, 1, param_1);
}
