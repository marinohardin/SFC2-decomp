// Unit:      unsorted/fn_0054E899.cpp
// Functions: 0x0054e899 to 0x0054e899, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tHexPoint.h"

// HYPOTHESIS: the owner is unknown; it holds a tHexPoint at +0x18 and returns it by value.
class fn_0054e899_owner
{
public:
	tHexPoint fn_0054e899() const;

	char	pad00[0x18];
	tHexPoint	m_18;
};

// FUNCTION: STARFLEETOP 0x0054e899
tHexPoint fn_0054e899_owner::fn_0054e899() const
{
	return m_18;
}
