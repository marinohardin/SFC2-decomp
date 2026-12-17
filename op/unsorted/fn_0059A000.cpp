// Unit:      unsorted/fn_0059A000.cpp
// Functions: 0x0059a137 to 0x0059a416, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0059a3cf.
struct fn_0059a3cf_elem
{
	fn_0059a3cf_elem(const fn_0059a3cf_elem&);
};

// FUNCTION: STARFLEETOP 0x0059a3a2
void fn_0059a3a2(fn_0059a3cf_elem* _P, const fn_0059a3cf_elem& _V)
{
	new ((void*)_P) fn_0059a3cf_elem(_V);
}
