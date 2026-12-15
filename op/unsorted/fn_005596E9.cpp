// Unit:      unsorted/fn_005596E9.cpp
// Functions: 0x005596e9 to 0x005596e9, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner is unknown; only the member at +0x28 is used here, handed out by address.
class fn_005596e9_owner
{
public:
	int *fn_005596e9();

	char	pad00[0x28];
	int	m_28;
};

// FUNCTION: STARFLEETOP 0x005596e9
int *fn_005596e9_owner::fn_005596e9()
{
	return &m_28;
}
