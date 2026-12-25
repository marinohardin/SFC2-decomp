// Unit:      unsorted/fn_00561735.cpp
// Functions: 0x00561735 to 0x005618de, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005618de_vector.h"
// The classes are in that header; empty lines keep the line numbers.
















// FUNCTION: STARFLEETOP 0x005618de
fn_005618de_elem *fn_005618de_vector::fn_005618de( fn_005618de_elem *aWhere, const fn_005618de_elem &aValue )
{
	unsigned int offset = aWhere - begin();
	fn_0042b50c( aWhere, 1, aValue );
	return begin() + offset;
}
