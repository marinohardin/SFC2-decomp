// Unit:      unsorted/fn_00557C15.cpp
// Functions: 0x00557c15 to 0x00557e2a, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00557dc2_owner
{
public:
	int fn_00557dc2(int a1);
	int fn_00557e2a(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00557dc2
int fn_00557dc2_owner::fn_00557dc2(int a1)
{
	return fn_00557e2a(m_8, 1, a1);
}
