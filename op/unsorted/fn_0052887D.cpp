#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIData.h"
#include "unsorted/fn_0090bed4_Object.h"

// HYPOTHESIS: 0x005289e7 initialises the part of the object at +0x1a4; its class is unknown.
void __fastcall fn_005289e7(void* p);

// HYPOTHESIS: this is the constructor of an unnamed class (five dwords, a hundred dwords and a
// member at +0x1a4); with no class to name it is written as a __fastcall function returning
// its object.
// FUNCTION: STARFLEETOP 0x005288a4
void* __fastcall fn_005288a4(void* p)
{
    fn_005289e7((char*)p + 0x1a4);
    long* values = (long*)p;
    int i;
    for (i = 0; i < 5; i++)
        values[i] = 0;
    for (i = 0; i < 100; i++)
        values[5 + i] = 0;
    return p;
}

void __fastcall fn_005289c4(void* p);
void __fastcall fn_005289fc(void* p);

// HYPOTHESIS: the type of the pointees that 0x00528532 is called on; its one dword argument is of
// unknown type.
class fn_00528532_Object
{
public:
    void fn_00528532(long a);
};

// HYPOTHESIS: the type of the hundred objects at +0x14, destroyed by 0x005289c4; the symbol table
// gives that callee as a __fastcall function here, so the inline destructor forwards to it.
class fn_005288cb_Element
{
public:
    ~fn_005288cb_Element() { fn_005289c4(this); }
    fn_00528532_Object* field_0[5];
    long field_14;
    long field_18;
    char pad_1c[8];
};

// HYPOTHESIS: the type of the member at +0x1a4, destroyed by 0x005289fc; its 0x10 bytes are what
// the 0x1b4 allocated by 0x00528e62 leaves for it.
class fn_005288cb_Member
{
public:
    ~fn_005288cb_Member() { fn_005289fc(this); }
    char pad_0[0x10];
};

// HYPOTHESIS: this is the destructor of the unnamed class constructed by 0x005288a4; the five
// objects at +0 have no destructor of their own and their type is unknown.
class fn_005288cb_Object
{
public:
    // MATCH-ONLY: 0x005288a4, which reads as this constructor, is claimed as a __fastcall function.
    fn_005288cb_Object() { fn_005288a4(this); }
    ~fn_005288cb_Object();
    void fn_0052893f(long a);
    fn_00528532_Object* field_0[5];
    fn_005288cb_Element* field_14[100];
    fn_005288cb_Member field_1a4;
};

// FUNCTION: STARFLEETOP 0x005288cb
fn_005288cb_Object::~fn_005288cb_Object()
{
    int i;
    for (i = 0; i < 5; i++)
    {
        if (field_0[i])
            delete field_0[i];
    }
    for (i = 0; i < 100; i++)
    {
        if (field_14[i])
            delete field_14[i];
    }
}

// FUNCTION: STARFLEETOP 0x0052893f
void fn_005288cb_Object::fn_0052893f(long a)
{
    int i;
    for (i = 0; i < 5; i++)
    {
        if (field_0[i])
            field_0[i]->fn_00528532(a);
    }
    for (i = 0; i < 100; i++)
    {
        if (field_14[i])
        {
            // MATCH-ONLY: the separate countdown; a plain 0..4 loop ends on the byte offset instead.
            int j = 0;
            for (int n = 5; n; n--, j++)
            {
                if (field_14[i]->field_0[j])
                    field_14[i]->field_0[j]->fn_00528532(a);
            }
        }
    }
}

// HYPOTHESIS: this is the constructor of an unnamed class (five dwords, two dword arguments kept
// at +0x14 and +0x18, a word at +0x1c and a float at +0x20); with no class to name it is written
// as a __fastcall function returning its object.
// MATCH-ONLY: the unused second parameter stands for edx, so that both arguments are on the stack.
// FUNCTION: STARFLEETOP 0x0052899c
void* __fastcall fn_0052899c(void* p, int, long a, long b)
{
    char* object = (char*)p;
    *(short*)(object + 0x1c) = 0;
    *(long*)(object + 0x14) = a;
    *(long*)(object + 0x18) = b;
    *(float*)(object + 0x20) = 0.0f;
    long* values = (long*)p;
    for (int i = 0; i < 5; i++)
        values[i] = 0;
    return p;
}

// HYPOTHESIS: only what the delete below needs: a vtable at +0 (0x007b03a4) and an inline,
// non-virtual destructor; the slot's name and signature are unknown.
class tRealitiveFlightPath
{
public:
    ~tRealitiveFlightPath() {}
    virtual void vfunction1();
};

// HYPOTHESIS: this is the destructor of the unnamed class constructed by 0x005288a4, deleting its
// five paths. The symbol table calls it ~tRealitiveFlightPath, but it treats +0 to +0x10 as
// pointers and stores that class's vtable into each pointee, so `this` is not a
// tRealitiveFlightPath; with no class to name it is written as a __fastcall function.
// FUNCTION: STARFLEETOP 0x005289c4
void __fastcall fn_005289c4(void* p)
{
    tRealitiveFlightPath** paths = (tRealitiveFlightPath**)p;
    for (int i = 0; i < 5; i++)
        delete paths[i];
}

// HYPOTHESIS: this deletes the path kept at +0xc of an unnamed class. The symbol table calls it
// ~tRealitiveFlightPath for the vtable it stores into the pointee, so `this` is not a
// tRealitiveFlightPath; with no class to name it is written as a __fastcall function.
// FUNCTION: STARFLEETOP 0x005289fc
void __fastcall fn_005289fc(void* p)
{
    delete *(tRealitiveFlightPath**)((char*)p + 0xc);
}

// HYPOTHESIS: this is the constructor of an unnamed class (four dwords set to -1, 0, 0, -1); with
// no class to name it is written as a __fastcall function returning its object.
// FUNCTION: STARFLEETOP 0x00528a11
void* __fastcall fn_00528a11(void* p)
{
    long* values = (long*)p;
    values[0] = -1;
    values[1] = 0;
    values[2] = 0;
    values[3] = -1;
    return p;
}

// HYPOTHESIS: this is the constructor of an unnamed class (four dword arguments, a cleared dword at
// +0xc and a byte at +0x20); with no class to name it is written as a __fastcall function returning
// its object.
// MATCH-ONLY: the unused second parameter stands for edx, so that the five arguments are on the stack.
// FUNCTION: STARFLEETOP 0x00528a23
void* __fastcall fn_00528a23(void* p, int, long a, long b, long c, long d, char e)
{
    long* values = (long*)p;
    values[0] = a;
    values[1] = b;
    values[3] = 0;
    values[2] = c;
    values[4] = d;
    ((char*)p)[0x20] = e;
    return p;
}

// HYPOTHESIS: this is another constructor of the class of 0x00528a23 (three dword arguments, a
// dword at +0xc set to 1, three dwords copied to +0x14 and a byte at +0x20); with no class to name
// it is written as a __fastcall function returning its object.
// MATCH-ONLY: the unused second parameter stands for edx, so that the five arguments are on the stack.
// FUNCTION: STARFLEETOP 0x00528a4d
void* __fastcall fn_00528a4d(void* p, int, long a, long b, long c, const long* d, char e)
{
    long* values = (long*)p;
    values[0] = a;
    values[1] = b;
    values[2] = c;
    values[3] = 1;
    values[5] = d[0];
    values[6] = d[1];
    values[7] = d[2];
    ((char*)p)[0x20] = e;
    return p;
}

// HYPOTHESIS: this reads the float at +0 of an unnamed class; with no class to name it is written
// as a __fastcall function.
// FUNCTION: STARFLEETOP 0x00528a88
float __fastcall fn_00528a88(const float* value)
{
    return value[0];
}

// HYPOTHESIS: the unnamed class that owns 0x00528a8b and the lookup 0x00528e62, which returns the
// object holding the hundred elements for an ID and writes the element's index (0xff for none); the
// argument types are guesses.
class fn_00528a8b_Object
{
public:
    fn_005288cb_Element* fn_00528a8b(long a, long b, long c);
    fn_005288cb_Object* fn_00528e62(long a, unsigned char* index, long c);
};

void* __fastcall fn_0052899c(void* p, int, long a, long b);

// FUNCTION: STARFLEETOP 0x00528a8b
fn_005288cb_Element* fn_00528a8b_Object::fn_00528a8b(long a, long b, long c)
{
    unsigned char first;
    unsigned char index;
    fn_005288cb_Object* object = fn_00528e62(a, &first, 0);
    if (!object)
        return 0;
    fn_00528e62(b, &index, c);
    if (index == 0xff)
        return 0;
    fn_005288cb_Element* element = object->field_14[index];
    if (element && element->field_18 != b)
    {
        delete element;
        element = 0;
    }
    if (!element)
    {
        // MATCH-ONLY: 0x0052899c, which reads as the element's constructor, is declared __fastcall,
        // so the new expression is written out and a zero stands for edx.
        void* memory = operator new(sizeof(fn_005288cb_Element));
        element = object->field_14[index] = (fn_005288cb_Element*)(memory ? fn_0052899c(memory, 0, a, b) : 0);
    }
    return element;
}

// HYPOTHESIS: the ID is an entity ID, and the object returned is the one the entity's AI data
// keeps at +0x18, created on first use.
// FUNCTION: STARFLEETOP 0x00528e62
fn_005288cb_Object* fn_00528a8b_Object::fn_00528e62(long a, unsigned char* index, long c)
{
    tAIData* data = g_p0090bed4->fn_0052327e(a, (char)c);
    if (!data)
    {
        if (index)
            *index = 0xff;
        return 0;
    }
    if (index)
        *index = data->m_10;
    if (!data->field_18)
        data->field_18 = new fn_005288cb_Object;
    return (fn_005288cb_Object*)data->field_18;
}

// HYPOTHESIS: the object at 0x008e1060 is the entity manager.
extern tEntityMgr g_008e1060;

// HYPOTHESIS: a __stdcall free function returning the distance between two entities by ID; the
// float return is taken from the callee.
// FUNCTION: STARFLEETOP 0x00528fbc
float __stdcall fn_00528fbc(const tID a, const tID b)
{
    return g_008e1060.mGetDistanceFromEntities(a, b);
}
