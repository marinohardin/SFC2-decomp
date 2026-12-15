// Unit:      unsorted/fn_0054BC22.cpp
// Functions: 0x0054bc22 to 0x0054bc22, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the owner is unknown; it holds a tHexPoint at +0x10 and returns it by value.
class fn_0054bc22_owner
{
public:
	tHexPoint fn_0054bc22() const;

	char	pad00[0x10];
	tHexPoint	m_10;
};

// FUNCTION: STARFLEETOP 0x0054bc22
tHexPoint fn_0054bc22_owner::fn_0054bc22() const
{
	return m_10;
}
