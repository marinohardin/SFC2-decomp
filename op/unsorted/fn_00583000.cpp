// Unit:      unsorted/fn_00583000.cpp
// Functions: 0x00583110 to 0x005838b1, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00583281_owner
{
public:
	int fn_00583281(int a1);
	int fn_005835f2(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00583281
int fn_00583281_owner::fn_00583281(int a1)
{
	return fn_005835f2(m_8, 1, a1);
}
