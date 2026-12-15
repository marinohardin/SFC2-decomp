// Unit:      unsorted/fn_0054F000.cpp
// Functions: 0x0054f181 to 0x0054f181, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include "unsorted/tCurrentTime.h"

// HYPOTHESIS: the owner is unknown; it holds a tCurrentTime at +0x10 and returns it by value.
class fn_0054f181_owner
{
public:
	tCurrentTime fn_0054f181() const;

	char	pad00[0x10];
	tCurrentTime	m_10;
};

// FUNCTION: STARFLEETOP 0x0054f181
tCurrentTime fn_0054f181_owner::fn_0054f181() const
{
	return m_10;
}
