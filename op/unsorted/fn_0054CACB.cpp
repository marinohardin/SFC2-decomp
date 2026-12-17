// Unit:      unsorted/fn_0054CACB.cpp
// Functions: 0x0054cacb to 0x0054cb8b, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054cb8b_owner
{
public:
	int fn_0054cb8b(int a1);
	int fn_0054c6bb(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0054cb8b
int fn_0054cb8b_owner::fn_0054cb8b(int a1)
{
	return fn_0054c6bb(m_8, 1, a1);
}
