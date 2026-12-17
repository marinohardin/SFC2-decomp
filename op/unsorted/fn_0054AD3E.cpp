// Unit:      unsorted/fn_0054AD3E.cpp
// Functions: 0x0054ad3e to 0x0054afd5, 7 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0054af61_owner
{
public:
	int fn_0054af61(int a1);
	int fn_0054afd5(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0054af61
int fn_0054af61_owner::fn_0054af61(int a1)
{
	return fn_0054afd5(m_8, 1, a1);
}
