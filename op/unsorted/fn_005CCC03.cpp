// Unit:      unsorted/fn_005CCC03.cpp
// Functions: 0x005ccc03 to 0x005ccf59, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005ccdef_owner
{
public:
	int fn_005ccdef(int a1);
	int fn_005cd590(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005ccdef
int fn_005ccdef_owner::fn_005ccdef(int a1)
{
	return fn_005cd590(m_8, 1, a1);
}
