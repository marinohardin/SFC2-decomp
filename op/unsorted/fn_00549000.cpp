// Unit:      unsorted/fn_00549000.cpp
// Functions: 0x00549d90 to 0x00549f51, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00549df6_owner
{
public:
	void fn_00549df6(int a1);

	char	pad00[0x13c];
	int	m_13c;
};

// FUNCTION: STARFLEETOP 0x00549df6
void fn_00549df6_owner::fn_00549df6(int a1)
{
	m_13c = a1;
}
