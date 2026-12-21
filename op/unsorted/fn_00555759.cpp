// Unit:      unsorted/fn_00555759.cpp
// Functions: 0x00555759 to 0x005557ab, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/tClientCharacter.h"

// HYPOTHESIS: the owner is unrecovered; it holds a tClientCharacter at +0x10 and assigns to it.
class fn_00555759_owner {
public:
	void fn_00555759(const tObject_00543551 *source);
	void fn_005557ab(const tClientCharacter &other);
	char m_00[0x10];
	tClientCharacter m_10;
};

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
