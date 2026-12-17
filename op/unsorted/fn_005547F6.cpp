// Unit:      unsorted/fn_005547F6.cpp
// Functions: 0x005547f6 to 0x00554c96, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005549d4_owner
{
public:
	int fn_005549d4(int a1);
	int fn_00554a3c(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005549d4
int fn_005549d4_owner::fn_005549d4(int a1)
{
	return fn_00554a3c(m_8, 1, a1);
}
