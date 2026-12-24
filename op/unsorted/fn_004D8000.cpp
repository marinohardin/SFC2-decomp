// Unit:      unsorted/fn_004D8000.cpp
// Functions: 0x004d8967 to 0x004d8a14, 3 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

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
