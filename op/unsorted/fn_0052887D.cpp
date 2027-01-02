#define tvectormath_all_members 1    // 0x00528b17 calls tPoint3::operator!=
#define tObject_0096eca8_CONSTRUCTED 1    // the global is defined below
#include "unsorted/tEntityMgr.h"
#include "unsorted/tAIData.h"
#include "unsorted/tAICaptain.h"
#include "unsorted/fn_0090bed4_Object.h"
#include "unsorted/tObject_0096eca8.h"
#include "unsorted/fn_00527c83_Holder.h"
#include <stdlib.h>
#include "Tiger/tvectormath.h"

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global; 0x004bd431 is its destructor wrapper.
// FUNCTION: STARFLEETOP 0x00528850
void fn_00528850()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a matrix that starts as identity; its name is not known.
// FUNCTION: STARFLEETOP 0x00528861
tMatrix g_0096ecb0;

// FUNCTION: STARFLEETOP 0x0052889a
// FUNCTION: STARFLEETOP 0x0052888e
// FUNCTION: STARFLEETOP 0x0052887d
tObject_0096eca8 gObject_0096eca8 = 1.0f;

void __fastcall fn_005289c4(void* p);
void __fastcall fn_005289fc(void* p);

#include "unsorted/fn_005288cb_Object.h"

// FUNCTION: STARFLEETOP 0x005288a4
fn_005288cb_Object::fn_005288cb_Object()
{
    int i;
    for (i = 0; i < 5; i++)
        field_0[i] = 0;
    for (i = 0; i < 100; i++)
        field_14[i] = 0;
}










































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

// HYPOTHESIS: the constructor of the element class, whose own name is unknown; 0x00528a8b calls it
// on the 0x24 bytes it allocates.
// FUNCTION: STARFLEETOP 0x0052899c
fn_005288cb_Element::fn_005288cb_Element(long a, long b)
{
    field_1c = 0;
    field_14 = a;
    field_18 = b;
    field_20 = 0.0f;
    for (int i = 0; i < 5; i++)
        field_0[i] = 0;
}

#include "unsorted/tRealitiveFlightPath.h"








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

// HYPOTHESIS: clears three floats and the dword at +0xc of an unnamed class.
// FUNCTION: STARFLEETOP 0x005289e7
void* __fastcall fn_005289e7(void* p)
{
    *(long*)((char*)p + 0xc) = 0;
    ((float*)p)[0] = 0.0f;
    ((float*)p)[1] = 0.0f;
    ((float*)p)[2] = 0.0f;
    return p;
}

// HYPOTHESIS: this deletes the path kept at +0xc of an unnamed class. The symbol table calls it
// ~tRealitiveFlightPath for the vtable it stores into the pointee, so `this` is not a
// tRealitiveFlightPath; with no class to name it is written as a __fastcall function.
// FUNCTION: STARFLEETOP 0x005289fc
void __fastcall fn_005289fc(void* p)
{
    delete *(tRealitiveFlightPath**)((char*)p + 0xc);
}

// FUNCTION: STARFLEETOP 0x00528a11
tObject_00528a11::tObject_00528a11()
{
    field_0x0 = -1;
    field_0x4 = 0;
    field_0x8 = 0;
    field_0xc = -1;
}

// FUNCTION: STARFLEETOP 0x00528a23
tObject_00528a11::tObject_00528a11(int param_1, int param_2, int param_3, int param_4, char param_5)
{
    field_0x0 = param_1;
    field_0x4 = param_2;
    field_0xc = 0;
    field_0x8 = param_3;
    field_0x10 = param_4;
    field_0x20 = param_5;
}

// HYPOTHESIS: a third constructor of the class, by its fields: a position in place of the ID, and 1
// at +0xc for it.
// FUNCTION: STARFLEETOP 0x00528a4d
tObject_00528a11::tObject_00528a11(int param_1, int param_2, int param_3, const tPoint3& param_4, char param_5)
{
    field_0x0 = param_1;
    field_0x4 = param_2;
    field_0x8 = param_3;
    field_0xc = 1;
    *(tPoint3*)field_0x14 = param_4;
    field_0x20 = param_5;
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
    fn_005288cb_Element* fn_00528a8b(long a, long b, char c);
    fn_005288cb_Object* fn_00528e62(long a, unsigned char* index, char c);
};

// FUNCTION: STARFLEETOP 0x00528a8b
fn_005288cb_Element* fn_00528a8b_Object::fn_00528a8b(long a, long b, char c)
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
        element = object->field_14[index] = new fn_005288cb_Element(a, b);
    return element;
}

// HYPOTHESIS: the object at 0x008e1060 is the entity manager.
extern tEntityMgr g_008e1060;

// HYPOTHESIS: the first argument is a selector: with 0 at +0xc the path is relative to the entity at
// +0x10, otherwise to the point at +0x14.
// FUNCTION: STARFLEETOP 0x00528b17
tRealitiveFlightPath *tObject_0096eca8::fn_00528b17(int *param_1, int param_2)
{
    const tObject_00528a11* selector = (const tObject_00528a11*)param_1;
    if (param_2 == -1)
        param_2 = selector->field_0x0;
    unsigned char index;
    fn_005288cb_Object* object = ((fn_00528a8b_Object*)this)->fn_00528e62(param_2, &index, 0);
    if (!object)
        return 0;
    tRealitiveFlightPath* path;
    if (selector->field_0xc == 0)
    {
        int other = selector->field_0x0 == param_2 ? selector->field_0x10 : selector->field_0x0;
        if (other == -1)
            return 0;
        fn_005288cb_Element* element = ((fn_00528a8b_Object*)this)->fn_00528a8b(param_2, other, selector->field_0x20);
        if (!element)
            return 0;
        if (param_2 == selector->field_0x0)
        {
            path = (tRealitiveFlightPath*)element->field_0[selector->field_0x4 * 5 + selector->field_0x8];
            if (path && !g_008e1060.mFindID(path->field_10))
            {
                delete path;
                path = 0;
            }
            if (!path)
            {
                tShipFlightPath* own = (tShipFlightPath*)fn_00528ddb(param_2, selector->field_0x4, selector->field_0x8, 0);
                tShipFlightPath* target = (tShipFlightPath*)fn_00528ddb(other, 0, 4, selector->field_0x20);
                path = new tRealitiveFlightPath(target, own, field_0x0);
                element->field_0[selector->field_0x4 * 5 + selector->field_0x8] = (fn_00528532_Object*)path;
            }
        }
        else
        {
            path = (tRealitiveFlightPath*)element->field_0[4];
            if (path && !g_008e1060.mFindID(path->field_10))
            {
                delete path;
                path = 0;
            }
            if (!path)
            {
                tShipFlightPath* own = (tShipFlightPath*)fn_00528ddb(param_2, 0, 4, selector->field_0x20);
                tShipFlightPath* target = (tShipFlightPath*)fn_00528ddb(other, selector->field_0x4, selector->field_0x8, 0);
                path = new tRealitiveFlightPath(target, own, field_0x0);
                element->field_0[4] = (fn_00528532_Object*)path;
            }
        }
    }
    else
    {
        path = object->field_1a4.field_c;
        if (path && (*(tPoint3*)object->field_1a4.field_0 != *(const tPoint3*)selector->field_0x14
            || !g_008e1060.mFindID(path->field_10)))
        {
            delete path;
            path = 0;
        }
        if (!path)
        {
            tShipFlightPath* own = (tShipFlightPath*)fn_00528ddb(selector->field_0x0, selector->field_0x4, selector->field_0x8, 0);
            path = new tRealitiveFlightPath(own, *(const tPoint3*)selector->field_0x14, field_0x0);
            object->field_1a4.field_c = path;
        }
    }
    if (path)
        path->vfunction2();
    return path;
}

// FUNCTION: STARFLEETOP 0x00528dad
void tObject_0096eca8::fn_00528dad(int aID)
{
    fn_005288cb_Object* object = ((fn_00528a8b_Object*)this)->fn_00528e62(aID, 0, 0);
    if (object)
    {
        for (int i = 0; i < 5; i++)
        {
            if (object->field_0[i])
                ((fn_00527c83_Holder*)object->field_0[i])->fn_00527c83();
        }
    }
}

// HYPOTHESIS: the object returned is a tShipFlightPath, by its constructor; the callers read it as a
// tObject_00528ddb.
// FUNCTION: STARFLEETOP 0x00528ddb
tObject_00528ddb *tObject_0096eca8::fn_00528ddb(int aID, int param_2, int param_3, char param_4)
{
    fn_005288cb_Object* object = ((fn_00528a8b_Object*)this)->fn_00528e62(aID, 0, param_4);
    if (!object)
        return 0;
    tShipFlightPath** path = (tShipFlightPath**)&object->field_0[param_2 * 5 + param_3];
    if (!*path)
        *path = new tShipFlightPath(aID, param_2, param_3, field_0x0);
    (*path)->vfunction2();
    return (tObject_00528ddb*)*path;
}

// HYPOTHESIS: the ID is an entity ID, and the object returned is the one the entity's AI data
// keeps at +0x18, created on first use.
// FUNCTION: STARFLEETOP 0x00528e62
fn_005288cb_Object* fn_00528a8b_Object::fn_00528e62(long a, unsigned char* index, char c)
{
    tAIData* data = g_p0090bed4->fn_0052327e(a, c);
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

#include "unsorted/fn_0052645c_Type.h"

// The definition is in unsorted/tRealitiveFlightPath.cpp.
short fn_00526ee6(float x, float y);

// HYPOTHESIS: the direction from the first entity to the second, by the first path kept for the
// pair, or from their positions when there is none.
// FUNCTION: STARFLEETOP 0x00528ed7
short tObject_0096eca8::fn_00528ed7(int aID, int aOtherID)
{
    fn_005288cb_Element* element = ((fn_00528a8b_Object*)this)->fn_00528a8b(aID, aOtherID, 1);
    if (element)
    {
        for (int i = 0; i < 1; i++)
        {
            for (int j = 0; j < 5; j++)
            {
                if (element->field_0[i * 5 + j])
                {
                    tRealitiveFlightPath* path = (tRealitiveFlightPath*)element->field_0[i * 5 + j];
                    path->vfunction2();
                    element->field_1c = path->fn_0052628e(0.0f);
                    element->field_20 = ((fn_0052645c_Type*)path)->fn_0052645c(0.0f);
                    return element->field_1c;
                }
            }
        }
        tEntity* entity = g_008e1060.mFindID(aID);
        tEntity* other = g_008e1060.mFindID(aOtherID);
        if (entity && other)
        {
            tPoint3 direction = other->fCurrPos - entity->fCurrPos;
            direction.mNormalize();
            return fn_00526ee6(direction.x, direction.y);
        }
    }
    return 0;
}

// The distance between two entities by ID. A member, though it reads no this: 0x0051959f and the
// other callers load ecx with the object at 0x0096eca8 for the call.
// FUNCTION: STARFLEETOP 0x00528fbc
float tObject_0096eca8::fn_00528fbc(long aID, long aOtherID)
{
    return g_008e1060.mGetDistanceFromEntities(aID, aOtherID);
}

#include "unsorted/tEntityShip.h"
#include "unsorted/tEntityControlShip.h"

// HYPOTHESIS: whether something with the speed given, sent by the first entity at the time given,
// catches the target ship, and after how long. The target turns away through four quarters while
// it speeds up, and then runs straight; the search ends after ten seconds.
// MATCH-ONLY: the inline reader of field_8b8 and the cast to double together make the copy go through
// the FPU (fld, fstp), as in the original; with either one alone the copy is a mov.
// FUNCTION: STARFLEETOP 0x00528fd1
bool tObject_0096eca8::fn_00528fd1(float param_1, int aID, int aTargetID, float param_4, float *param_5)
{
    *param_5 = 0.0f;
    tEntityShip* ship = (tEntityShip*)g_008e1060.fn_0042496f(aTargetID);
    if (!ship)
        return false;
    tObject_00528a11 selector(aID, 0, 0, ship->fCurrPos, 0);
    tRealitiveFlightPath* path = fn_00528b17((int*)&selector, aTargetID);
    if (!path)
        return false;
    short angle = path->fn_0052628e(param_4);
    if (angle > 0x1000)
        angle = 0x2000 - angle;
    float distance = ((fn_0052645c_Type*)path)->fn_0052645c(param_4);
    float speed = ship->vfunction63();
    float maxSpeed = (float)(double)ship->fn_inline_8b8();
    float factor = ship->vfunction55();
    float acceleration = 100.0f;
    tEntityControlShip* control = (tEntityControlShip*)ship->vfunction8();
    int turn = (int)control->fn_0042222a(ship->field_8a4, 0);
    if (param_1 <= 0.0f)
        return false;
    if (distance <= 0.0f)
        return angle <= 0x800 ? true : false;
    if (maxSpeed > 0.0f && turn > 0.0f)
    {
        *param_5 = 0.0f;
        if (angle < 0x400)
        {
            float time = (float)(0x400 - angle) / turn;
            speed += time * acceleration;
            if (speed > maxSpeed)
            {
                speed = maxSpeed;
                acceleration = 0.0f;
            }
            turn = (int)control->fn_0042222a(factor * speed, 0);
            float closing = speed * 0.8f + param_1;
            if (distance / closing < time)
            {
                *param_5 += distance / closing;
                return true;
            }
            *param_5 += time;
            angle = 0x400;
            distance -= closing * time;
        }
        if (angle < 0x800)
        {
            float time = (float)(0x800 - angle) / turn;
            speed += time * acceleration;
            if (speed > maxSpeed)
            {
                speed = maxSpeed;
                acceleration = 0.0f;
            }
            turn = (int)control->fn_0042222a(factor * speed, 0);
            float closing = speed * 0.5f + param_1;
            if (distance / closing < time)
            {
                *param_5 += distance / closing;
                return true;
            }
            *param_5 += time;
            angle = 0x800;
            distance -= closing * time;
        }
        if (angle < 0xc00)
        {
            float time = (float)(0xc00 - angle) / turn;
            speed += time * acceleration;
            float closing = param_1 - speed * 0.5f;
            if (closing < 0.0f)
                return false;
            if (speed > maxSpeed)
            {
                speed = maxSpeed;
                acceleration = 0.0f;
            }
            turn = (int)control->fn_0042222a(factor * speed, 0);
            if (distance / closing < time)
            {
                *param_5 += distance / closing;
                return true;
            }
            *param_5 += time;
            angle = 0xc00;
            distance -= closing * time;
        }
        if (angle < 0x10cc)
        {
            float time = (float)(0x10cc - angle) / turn;
            speed += time * acceleration;
            float closing = param_1 - speed * 0.8f;
            if (closing < 0.0f)
                return false;
            if (speed > maxSpeed)
            {
                speed = maxSpeed;
                acceleration = 0.0f;
            }
            turn = (int)control->fn_0042222a(factor * speed, 0);
            if (distance / closing < time)
            {
                *param_5 += distance / closing;
                return true;
            }
            *param_5 += time;
            angle = 0x10cc;
            distance -= closing * time;
        }
        while (distance > 0.0f && *param_5 < 10.0f)
        {
            speed += acceleration;
            float closing = param_1 - speed;
            if (closing < 0.0f)
                return false;
            if (distance > closing && acceleration != 0.0f)
            {
                distance -= closing;
                if (speed > maxSpeed)
                {
                    speed = maxSpeed;
                    acceleration = 0.0f;
                }
                *param_5 += 1.0f;
            }
            else
            {
                *param_5 += distance / closing;
                distance = 0.0f;
            }
        }
        return true;
    }
    *param_5 = distance / param_1;
    return true;
}
