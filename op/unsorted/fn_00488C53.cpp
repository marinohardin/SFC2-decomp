// Unit:      unsorted/fn_00488C53.cpp
// Functions: 0x00488c53 to 0x00488ecf, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00488e86_owner
{
public:
	int fn_00488e86(int a1);
	int fn_00488ecf(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00488e86
int fn_00488e86_owner::fn_00488e86(int a1)
{
	return fn_00488ecf(m_8, 1, a1);
}
