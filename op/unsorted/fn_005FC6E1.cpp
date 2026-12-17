// Unit:      unsorted/fn_005FC6E1.cpp
// Functions: 0x005fc6e1 to 0x005fc7c3, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005fc7bc_owner
{
public:
	int fn_005fc7bc();

	char	pad00[0xf8];
	int	m_f8;
};

// FUNCTION: STARFLEETOP 0x005fc7bc
int fn_005fc7bc_owner::fn_005fc7bc()
{
	return m_f8;
}
