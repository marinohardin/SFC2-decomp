// Unit:      unsorted/fn_00555BA7.cpp
// Functions: 0x00555ba7 to 0x00555ba7, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner is unknown; only the member at +0x110 is used here, handed out by address.
class fn_00555ba7_owner
{
public:
	int *fn_00555ba7();

	char	pad00[0x110];
	int	m_110;
};

// FUNCTION: STARFLEETOP 0x00555ba7
int *fn_00555ba7_owner::fn_00555ba7()
{
	return &m_110;
}
