// Unit:      unsorted/fn_00463000.cpp
// Functions: 0x00463046 to 0x00463381, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00463046_owner
{
public:
	int fn_00463046(int a1);
	int fn_004630dd(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00463046
int fn_00463046_owner::fn_00463046(int a1)
{
	return fn_004630dd(m_8, 1, a1);
}
