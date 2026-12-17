// Unit:      unsorted/fn_00531000.cpp
// Functions: 0x00531003 to 0x005318a8, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005315bd_owner
{
public:
	int fn_005315bd(int a1);
	int fn_00531622(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x005315bd
int fn_005315bd_owner::fn_005315bd(int a1)
{
	return fn_00531622(m_8, 1, a1);
}
