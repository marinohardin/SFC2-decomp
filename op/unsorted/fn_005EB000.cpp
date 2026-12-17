// Unit:      unsorted/fn_005EB000.cpp
// Functions: 0x005eb34a to 0x005eb6d6, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005eb438_owner
{
public:
	int fn_005eb438(int a1);
	int fn_005eb4a0(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005eb438
int fn_005eb438_owner::fn_005eb438(int a1)
{
	return fn_005eb4a0(m_8, 1, a1);
}
