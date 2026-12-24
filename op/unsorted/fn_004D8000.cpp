// Unit:      unsorted/fn_004D8000.cpp
// Functions: 0x004d8967 to 0x004d8a14, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_004d8a82_element.h"

void* fn_004d8a14(void* first, void* last, void* dest);

// HYPOTHESIS: the 16-byte record of the array at 0x004d703f, compared by its first float.
struct fn_004d8967_Record
{
    float m00;
    float m04;
    float m08;
    float m0c;
};

inline fn_004d8967_Record* fn_004d8967_find(fn_004d8967_Record* first, fn_004d8967_Record* last)
{
    for (fn_004d8967_Record* prev; (prev = first) != last && ++first != last; ) {
        if (prev->m00 == first->m00)
            return prev;
    }
    return last;
}

// FUNCTION: STARFLEETOP 0x004d8967
void* fn_004d8967(void* first, void* last)
{
    fn_004d8967_Record* found =
        fn_004d8967_find((fn_004d8967_Record*)first, (fn_004d8967_Record*)last);
    return fn_004d8a14(found, last, found);
}

// HYPOTHESIS: the third argument is unused; the body is that of the library's std::sort for the record.
// MATCH-ONLY: written out, because VC6 leaves std::_Sort_0 out of line through std::sort.
// FUNCTION: STARFLEETOP 0x004d8999
void fn_004d8999(void* first, void* last, int arg)
{
    fn_004d8a82_element* f = (fn_004d8a82_element*)first;
    fn_004d8a82_element* l = (fn_004d8a82_element*)last;
    if (l - f <= std::_SORT_MAX)
        std::_Insertion_sort(f, l);
    else
    {
        std::_Sort(f, l, (fn_004d8a82_element*)0);
        std::_Insertion_sort(f, f + std::_SORT_MAX);
        for (f += std::_SORT_MAX; f != l; ++f)
            std::_Unguarded_insert(f, fn_004d8a82_element(*f));
    }
}

// HYPOTHESIS: the library's unique_copy for forward iterators, over the record.
// FUNCTION: STARFLEETOP 0x004d8a14
void* fn_004d8a14(void* first, void* last, void* dest)
{
    fn_004d8967_Record* source = (fn_004d8967_Record*)first;
    fn_004d8967_Record* out = (fn_004d8967_Record*)dest;
    if (source == last)
        return out;
    fn_004d8967_Record* prev = source;
    for (*out++ = *source; ++source != last; )
    {
        if (!(prev->m00 == source->m00))
        {
            prev = source;
            *out++ = *source;
        }
    }
    return out;
}
