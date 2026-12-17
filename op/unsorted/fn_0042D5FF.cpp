// Unit:      unsorted/fn_0042D5FF.cpp
// Functions: 0x0042d5ff to 0x0042dd36, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0055fe12.
struct fn_0055fe12_elem
{
	fn_0055fe12_elem(const fn_0055fe12_elem&);
};

// FUNCTION: STARFLEETOP 0x0042dd36
void fn_0042dd36(fn_0055fe12_elem* _P, const fn_0055fe12_elem& _V)
{
	new ((void*)_P) fn_0055fe12_elem(_V);
}
