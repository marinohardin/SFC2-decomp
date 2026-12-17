// Unit:      unsorted/fn_00517000.cpp
// Functions: 0x005171b6 to 0x00517edc, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005171b6_owner
{
public:
	void fn_005171b6();

	char	pad00[0x60];
	int	m_60;
	int	m_64;
};

// FUNCTION: STARFLEETOP 0x005171b6
void fn_005171b6_owner::fn_005171b6()
{
	m_64 = 1;
	m_60 = 3;
}
