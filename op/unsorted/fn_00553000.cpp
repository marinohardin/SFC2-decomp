// Unit:      unsorted/fn_00553000.cpp
// Functions: 0x005531b1 to 0x005531b1, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner is unknown; only the member at +0xe0 is used here, handed out by address.
class fn_005531b1_owner
{
public:
	int *fn_005531b1();

	char	pad00[0xe0];
	int	m_e0;
};

// FUNCTION: STARFLEETOP 0x005531b1
int *fn_005531b1_owner::fn_005531b1()
{
	return &m_e0;
}
