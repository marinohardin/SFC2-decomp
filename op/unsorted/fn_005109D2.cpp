#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose empty destructor is folded to 0x004bd431;
// no code names the object or its class.
// FUNCTION: STARFLEETOP 0x005109af
void fn_005109af()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a matrix at 0x0096d618 that starts as identity; no unit reads it by name yet.
// FUNCTION: STARFLEETOP 0x005109c0
tMatrix g_0096d618;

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

#define TINDIVIDUALSHIPSYSTEM_SLOT9_TAKES_VOICE	// MATCH-ONLY: 0x00510b55 calls the slot with arguments
#include "unsorted/fn_005717f7_vector.h"
#include "unsorted/tApplication.h"

#include "unsorted/fn_00510a85_object.h"

#include <list>
#include "unsorted/tObject_0051c280_arg.h"
#include "unsorted/tIndividualShipSystem.h"	// g_0084b47c

// MATCH-ONLY: the library member claimed at 0x0051cf6d, by a name of its own: named as the library's, VC6 would emit a second copy here.
struct fn_0051cf6d_owner { std::list<tObject_0051c280_arg>::iterator fn_0051cf6d( std::list<tObject_0051c280_arg>::iterator _P, const tObject_0051c280_arg& _X ); };

// HYPOTHESIS: the list's node allocator, as in unsorted/fn_0051C000.cpp.
int* __stdcall fn_005d6b3c(int* a, int* b);

// HYPOTHESIS: class of 0x00510f8a; a list head pointer at +4 and an element count at +8.
class fn_00510f8a_object {
public:
    void fn_00510f8a();
    void fn_00510fad();
    int pad00[1];
    fn_005d6a72_list* m04;
    int m08;
};

// HYPOTHESIS: the object held at +8 of the 0x00510ff6 class; only the callee is known.
class fn_00511048_object;

// HYPOTHESIS: class of 0x00510ff6; only the members this function touches are known.
class fn_00510ff6_object {
public:
    void fn_00510ff6(int param_1);
    int pad00[2];
    fn_00511048_object* m08;
};

#include "unsorted/fn_00510f11_record.h"
#include "unsorted/fn_0090be9c_type.h"
#include "unsorted/tObject_0092deb4.h"

// HYPOTHESIS: the table of voice messages at 0x007ab110, ended by an id of -1.
struct fn_007ab110_entry {
    int m00;
    int m04;
    int m08;
    int m0c;
    int m10;
};
extern fn_007ab110_entry g_007ab110[];

// HYPOTHESIS: the empty vector at +0xc: its allocator byte, then three null pointers.
// MATCH-ONLY: serves 0x00510a05; with the four stores written in the constructor itself VC6 moves
// the two -1 stores up to the call.
struct fn_00510a05_vector {
    char m00;
    int m04;
    int m08;
    int m0c;
    void Construct(const char& allocator) { m00 = allocator; m04 = 0; m08 = 0; m0c = 0; }
};

// HYPOTHESIS: the constructor; the list at +0 and the vector at +0xc are written out member by
// member, both taking their empty allocator from the same uninitialized byte.
// FUNCTION: STARFLEETOP 0x00510a05
fn_00510a85_object::fn_00510a85_object()
{
    char allocator;
    *(char*)&m00 = allocator;
    m04 = (fn_005d6a72_list*)fn_005d6b3c(0, 0);
    m08 = 0;
    ((fn_00510a05_vector*)&m0c)->Construct(allocator);
    m28 = -1;
    m2c = -1;
    m20 = 0;
    pad18[1] = 0;
    m24 = 0;
    m30 = 0;
    m31 = 0;
    m34 = 0;
}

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

// FUNCTION: STARFLEETOP 0x00510a85
void fn_00510a85_object::fn_00510a85(int param)
{
    if (!fn_00510e00() && m20 != 0)
        fn_00510c00(param);
}

// FUNCTION: STARFLEETOP 0x00510aa6
void fn_00510a85_object::fn_00510aa6(int param)
{
    if (!fn_00510e00() && m20 >= 3) {
        tObject_0051c280_arg entry;
        entry.field_0x0 = -1;
        entry.field_0x4 = param;
        entry.field_0x8 = 3;
        entry.field_0xc = 0;
        entry.field_0x10 = 2;
        ((fn_0051cf6d_owner*)this)->fn_0051cf6d(((std::list<tObject_0051c280_arg>*)this)->end(), entry);
        ((fn_00510f8a_object*)this)->fn_00510fad();
    }
}

// FUNCTION: STARFLEETOP 0x00510af7
void fn_00510a85_object::fn_00510af7()
{
    fn_00510d8f();
    m20 = g_p008cc580->vfunction5("Sound", "voice", 0);
}

// FUNCTION: STARFLEETOP 0x00510b1b
void fn_00510a85_object::fn_00510b1b()
{
    g_p008cc580->vfunction6("Sound", "voice", m20);
    fn_004adc89();
    fn_00510b46();
}

// MATCH-ONLY: the range erase is claimed in unsorted/fn_00511000.cpp.
template<> std::vector<fn_00510f11_record>::iterator std::vector<fn_00510f11_record>::erase( iterator first, iterator last );

// FUNCTION: STARFLEETOP 0x00510b46
void fn_00510a85_object::fn_00510b46()
{
    ((std::vector<fn_00510f11_record>*)&m0c)->clear();
}

// FUNCTION: STARFLEETOP 0x00510b55
void fn_00510a85_object::fn_00510b55()
{
    if (g_0084b47c->vfunction5(m2c))
        return;
    if (m34 > 0) {
        m34--;
        return;
    }
    m2c = -1;
    m28 = -1;
    m34 = 0;
    m30 = 0;
    m31 = 0;
    if (m08 != 0) {
        tObject_0051c280_arg entry = ((std::list<tObject_0051c280_arg>*)this)->front();
        if (entry.field_0xc + 1 >= entry.field_0x10) {
            ((fn_00510f8a_object*)this)->fn_00510f8a();
            return;
        }
        m2c = g_0084b47c->vfunction10(entry.field_0x4, -1);
        m28 = entry.field_0x0;
        m34 = 20;
        if (fn_00510e08(entry.field_0x0))
            m30 = 1;
        if (fn_00510e29(entry.field_0x0))
            m31 = 1;
        ((fn_00510f8a_object*)this)->fn_00510f8a();
    }
}

// FUNCTION: STARFLEETOP 0x00510c00
void fn_00510a85_object::fn_00510c00(int param)
{
    if (m24 || param == m28)
        return;
    if (fn_00510e08(param) && m30)
        return;
    if (fn_00510e29(param) && m31)
        return;
    if (fn_00510e82() && fn_00510e08(param))
        return;
    if (fn_00510e82() && fn_00510e29(param))
        return;
    if (fn_00510ebb() && fn_00510e4a(param))
        return;
    if (fn_00510ee6() && fn_00510e75(param))
        return;
    int race = gObject_0092deb4->vfunction39();
    for (fn_00510f11_record* p = (fn_00510f11_record*)m0c.m04; p != (fn_00510f11_record*)m14; p++) {
        fn_00510f11_record rec = *p;
        if (rec.m04 == param && rec.m00 == race) {
            if (rec.m08 > m20)
                return;
            if (rec.m08 == 3 && (unsigned int)m08 >= 2)
                return;
            if (rec.m08 == 2 && (unsigned int)m08 >= 3)
                return;
            tObject_0051c280_arg entry;
            entry.field_0x0 = param;
            entry.field_0x8 = rec.m08;
            entry.field_0xc = 0;
            entry.field_0x10 = rec.m14;
            if (rec.m0c == rec.m10) {
                entry.field_0x4 = rec.m0c;
            } else {
                fn_0090be9c_type* source = g_0090be9c;
                entry.field_0x4 = (int)((double)source->vfunction7() * (rec.m10 - rec.m0c + 1) / source->field_20) + rec.m0c;
            }
            ((fn_0051cf6d_owner*)this)->fn_0051cf6d(((std::list<tObject_0051c280_arg>*)this)->end(), entry);
            ((fn_00510f8a_object*)this)->fn_00510fad();
            return;
        }
    }
}

// FUNCTION: STARFLEETOP 0x00510d8f
void fn_00510a85_object::fn_00510d8f()
{
    for (int i = 0; g_007ab110[i].m00 != -1; i++) {
        fn_00510f11_record rec;
        rec.m04 = g_007ab110[i].m00;
        rec.m00 = g_007ab110[i].m04;
        rec.m0c = g_007ab110[i].m08;
        rec.m10 = g_007ab110[i].m0c;
        rec.m08 = g_007ab110[i].m10;
        switch (rec.m08) {
        case 2:
            rec.m14 = 3;
            break;
        default:
            rec.m14 = 3;
            break;
        case 3:
            rec.m14 = 2;
            break;
        case 1:
            rec.m14 = 4;
            break;
        }
        ((fn_00510ff6_object*)&m0c)->fn_00510ff6((int)&rec);
    }
}

// FUNCTION: STARFLEETOP 0x00510e00
char fn_00510a85_object::fn_00510e00()
{
    return (unsigned int)m08 >= 4;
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

// The class is in the header; empty lines keep the line numbers.
#include "unsorted/fn_00510f11_object.h"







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

// HYPOTHESIS: this class's destructor is the one claimed at 0x00510a50 under another class name,
// so the global's atexit destructor (0x00510f70, not scored) would jump straight to it.
inline fn_00510a85_object::~fn_00510a85_object()
{
    ((fn_00510a50_object*)this)->fn_00510a50_object::~fn_00510a50_object();
}

// HYPOTHESIS: the voice message queue at 0x0096d5e0.
// FUNCTION: STARFLEETOP 0x00510f70
// FUNCTION: STARFLEETOP 0x00510f64
// FUNCTION: STARFLEETOP 0x00510f5a
fn_00510a85_object g_0096d5e0;

// HYPOTHESIS: the startup code that points the queue pointer at 0x0096d5d8 to the queue above.
// FUNCTION: STARFLEETOP 0x00510f7f
void fn_00510f7f()
{
	g_p0096d5d8 = &g_0096d5e0;
}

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

void __stdcall fn_00511048(fn_00511048_object* object, int param_1, int param_2);

// FUNCTION: STARFLEETOP 0x00510ff6
void fn_00510ff6_object::fn_00510ff6(int param_1)
{
    fn_00511048(m08, 1, param_1);
}
