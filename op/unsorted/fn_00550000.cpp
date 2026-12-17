// Unit:      unsorted/fn_00550000.cpp
// Functions: 0x00550092 to 0x005503ac, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00550344_owner
{
public:
	int fn_00550344(int a1);
	int fn_005503ac(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00550344
int fn_00550344_owner::fn_00550344(int a1)
{
	return fn_005503ac(m_8, 1, a1);
}
