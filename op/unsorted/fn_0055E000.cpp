// Unit:      unsorted/fn_0055E000.cpp
// Functions: 0x0055e064 to 0x0055e326, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <new>

// HYPOTHESIS: the library allocator construct() instantiation for an element type whose copy constructor is at 0x0055e1cd.
struct fn_0055e1cd_elem
{
	fn_0055e1cd_elem(const fn_0055e1cd_elem&);
};

// FUNCTION: STARFLEETOP 0x0055e1a0
void fn_0055e1a0(fn_0055e1cd_elem* _P, const fn_0055e1cd_elem& _V)
{
	new ((void*)_P) fn_0055e1cd_elem(_V);
}
