// Unit:      unsorted/fn_00605000.cpp
// Functions: 0x0060504a to 0x0060504a, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// The vector is in unsorted/fn_0060504a_vector.h; empty lines keep the line numbers.
#include "unsorted/fn_0060504a_vector.h"






















// HYPOTHESIS: the STL vector's insert(_P, _X).
// FUNCTION: STARFLEETOP 0x0060504a
fn_0060504a_elem *fn_0060504a_vector::fn_0060504a(fn_0060504a_elem *_P, const fn_0060504a_elem &_X)
{
	fn_0060504a_elem *_F = _First;
	fn_005de471(_P, 1, _X);
	return (_First + (_P - _F));
}
