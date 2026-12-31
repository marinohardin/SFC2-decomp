#define tvectormath_destructor
#include "Tiger/tvectormath.h"
#include <string.h>

#include "unsorted/fn_004635ea_Object.h"









fn_004635ea_Object fn_004634f7(fn_004635ea_Object a, fn_004635ea_Object b, fn_004635ea_Object c);
fn_004635ea_Object* fn_00463575(fn_004635ea_Object* first, fn_004635ea_Object* last, fn_004635ea_Object pivot);

// HYPOTHESIS: a global tMatrix at 0x0090d5b8; its name is not known.
// FUNCTION: STARFLEETOP 0x0046342c
// FUNCTION: STARFLEETOP 0x004635d8
tMatrix g_0090d5b8;

// HYPOTHESIS: the standard library's sort loop, instantiated for this record; the third argument
// only carries the value type.
// FUNCTION: STARFLEETOP 0x00463438
void fn_00463438(fn_004635ea_Object* first, fn_004635ea_Object* last, fn_004635ea_Object*)
{
    for (; 16 < last - first; )
    {
        fn_004635ea_Object* middle = fn_00463575(first, last, fn_004634f7(fn_004635ea_Object(*first),
            fn_004635ea_Object(*(first + (last - first) / 2)), fn_004635ea_Object(*(last - 1))));
        if (last - middle <= middle - first)
            fn_00463438(middle, last, (fn_004635ea_Object*)0), last = middle;
        else
            fn_00463438(first, middle, (fn_004635ea_Object*)0), first = middle;
    }
}

// HYPOTHESIS: the standard library's median of three, instantiated for this record.
// FUNCTION: STARFLEETOP 0x004634f7
fn_004635ea_Object fn_004634f7(fn_004635ea_Object a, fn_004635ea_Object b, fn_004635ea_Object c)
{
    if (a < b)
        return (b < c ? b : a < c ? c : a);
    else
        return (a < c ? a : b < c ? c : b);
}

// HYPOTHESIS: the standard library's unguarded partition and swap, instantiated for this record.
// FUNCTION: STARFLEETOP 0x00463575
fn_004635ea_Object* fn_00463575(fn_004635ea_Object* first, fn_004635ea_Object* last, fn_004635ea_Object pivot)
{
    for (; ; ++first)
    {
        for (; *first < pivot; ++first)
            ;
        for (; pivot < *--last; )
            ;
        if (last <= first)
            return first;
        fn_004635ea_Object temp = *first;
        *first = *last;
        *last = temp;
    }
}

// FUNCTION: STARFLEETOP 0x004635ea
bool fn_004635ea_Object::operator<(const fn_004635ea_Object& other) const
{
    return stricmp(m00, other.m00) < 0;
}

extern char *g_00844998;

// HYPOTHESIS: the pointer at 0x0090d5fc to a control name; its name is not known.
// FUNCTION: STARFLEETOP 0x00463607
char *g_0090d5fc = g_00844998;
