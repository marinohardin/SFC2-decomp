// Unit:      unsorted/fn_00555759.cpp
// Functions: 0x00555759 to 0x005557ab, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tClientCharacter.h"

#include "unsorted/fn_00555759_owner.h"








// FUNCTION: STARFLEETOP 0x00555759
void fn_00555759_owner::fn_00555759(const tObject_00543551 *source)
{
	tClientCharacter copy(source);
	m_10 = copy;
}

// FUNCTION: STARFLEETOP 0x005557ab
void fn_00555759_owner::fn_005557ab(const tClientCharacter &other)
{
	m_10 = other;
}
