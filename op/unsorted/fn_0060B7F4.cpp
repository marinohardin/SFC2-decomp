// Unit:      unsorted/fn_0060B7F4.cpp
// Functions: 0x0060b7f4 to 0x0060be49, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0060be49.
struct fn_0060be49_elem
{
	fn_0060be49_elem(const fn_0060be49_elem&);
};

// FUNCTION: STARFLEETOP 0x0060be1c
void fn_0060be1c(fn_0060be49_elem* _P, const fn_0060be49_elem& _V)
{
	new ((void*)_P) fn_0060be49_elem(_V);
}
