// Unit:      unsorted/fn_0055F80D.cpp
// Functions: 0x0055f80d to 0x0055f80d, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string>

// HYPOTHESIS: the owner is unknown; it holds a string at +0x10 that this member assigns.
class fn_0055f80d_owner
{
public:
	void fn_0055f80d(const std::string &text);

	char	pad00[0x10];
	std::string	m_10;
};

// FUNCTION: STARFLEETOP 0x0055f80d
void fn_0055f80d_owner::fn_0055f80d(const std::string &text)
{
	m_10 = text;
}
