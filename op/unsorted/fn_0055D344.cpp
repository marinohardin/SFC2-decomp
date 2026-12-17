// Unit:      unsorted/fn_0055D344.cpp
// Functions: 0x0055d344 to 0x0055d86e, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0055d806_owner
{
public:
	int fn_0055d806(int a1);
	int fn_0055d86e(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0055d806
int fn_0055d806_owner::fn_0055d806(int a1)
{
	return fn_0055d86e(m_8, 1, a1);
}
