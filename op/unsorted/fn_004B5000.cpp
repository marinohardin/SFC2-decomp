// Unit:      unsorted/fn_004B5000.cpp
// Functions: 0x004b52fe to 0x004b5776, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004b550b_owner
{
public:
	void fn_004b550b();

	char	pad00[0x1f6];
	char	m_1f6;
};

// FUNCTION: STARFLEETOP 0x004b550b
void fn_004b550b_owner::fn_004b550b()
{
	m_1f6 = 1;
}
