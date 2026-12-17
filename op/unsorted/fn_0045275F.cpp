// Unit:      unsorted/fn_0045275F.cpp
// Functions: 0x0045275f to 0x00452d93, 11 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00452a47_owner
{
public:
	int fn_00452a47(int a1);
	int fn_00452b6f(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00452a47
int fn_00452a47_owner::fn_00452a47(int a1)
{
	return fn_00452b6f(m_8, 1, a1);
}
