// Unit:      unsorted/fn_005E4942.cpp
// Functions: 0x005e4942 to 0x005e4942, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the owner is a record whose members are copied one by one (an assignment
// operator); the layout is read from the copies, the types are guesses.
class fn_005e4942_owner
{
public:
	fn_005e4942_owner *fn_005e4942(const fn_005e4942_owner *other);

	char pad00[0x8];
	int m_8;
	char m_c;
	int m_10;
	int m_14;
	tHexPoint m_18;
	int m_2c;
	char pad30[0x40 - 0x30];
	char m_40;
	int m_44;
	int m_48;
	int m_4c;
	int m_50;
	char pad54[0x58 - 0x54];
	int m_58;
	char m_5c;
	int m_60;
};

// FUNCTION: STARFLEETOP 0x005e4942
fn_005e4942_owner *fn_005e4942_owner::fn_005e4942(const fn_005e4942_owner *other)
{
	m_8 = other->m_8;
	m_c = other->m_c;
	m_10 = other->m_10;
	m_14 = other->m_14;
	m_18 = other->m_18;
	m_2c = other->m_2c;
	m_48 = other->m_48;
	m_4c = other->m_4c;
	m_50 = other->m_50;
	m_58 = other->m_58;
	m_5c = other->m_5c;
	m_60 = other->m_60;
	m_40 = other->m_40;
	m_44 = other->m_44;
	return this;
}
