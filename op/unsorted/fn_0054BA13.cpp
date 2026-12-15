// Unit:      unsorted/fn_0054BA13.cpp
// Functions: 0x0054ba13 to 0x0054ba13, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
#include <string>

// HYPOTHESIS: the owner is unknown; it holds a string at +0x10 that this member returns by copy.
class fn_0054ba13_owner
{
public:
	std::string fn_0054ba13() const;

	char	pad00[0x10];
	std::string	m_10;
};

// FUNCTION: STARFLEETOP 0x0054ba13
std::string fn_0054ba13_owner::fn_0054ba13() const
{
	return m_10;
}
