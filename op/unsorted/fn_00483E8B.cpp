// Unit:      unsorted/fn_00483E8B.cpp
// Functions: 0x00483e8b to 0x00483f4a, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004635ea_Object.h"

fn_004635ea_Object fn_004634f7(fn_004635ea_Object a, fn_004635ea_Object b, fn_004635ea_Object c);
fn_004635ea_Object* fn_00463575(fn_004635ea_Object* first, fn_004635ea_Object* last, fn_004635ea_Object pivot);

// HYPOTHESIS: a second copy of the sort loop of 0x00463438, for the same record.
// FUNCTION: STARFLEETOP 0x00483e8b
void fn_00483e8b(fn_004635ea_Object* first, fn_004635ea_Object* last, fn_004635ea_Object*)
{
    for (; 16 < last - first; )
    {
        fn_004635ea_Object* middle = fn_00463575(first, last, fn_004634f7(fn_004635ea_Object(*first),
            fn_004635ea_Object(*(first + (last - first) / 2)), fn_004635ea_Object(*(last - 1))));
        if (last - middle <= middle - first)
            fn_00483e8b(middle, last, (fn_004635ea_Object*)0), last = middle;
        else
            fn_00483e8b(first, middle, (fn_004635ea_Object*)0), first = middle;
    }
}

#include <algorithm>

// HYPOTHESIS: the library's _Insertion_sort_1 (<algorithm>) for the same record; the last argument
// only carries the type.
// FUNCTION: STARFLEETOP 0x00483f4a
void fn_00483f4a( fn_004635ea_Object* first, fn_004635ea_Object* last, fn_004635ea_Object* )
{
    if (first != last)
        for (fn_004635ea_Object* middle = first; ++middle != last; )
        {
            fn_004635ea_Object value = *middle;
            if (!(value < *first))
                std::_Unguarded_insert(middle, value);
            else
            {
                std::copy_backward(first, middle, middle + 1);
                *first = value;
            }
        }
}
