// Unit:      unsorted/fn_00535998.cpp
// Functions: 0x00535998 to 0x00535de0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00535a23_owner
{
public:
	int fn_00535a23(int a1, int a2);
	int fn_00535c7d(int, int);
	int fn_00535a47(int, int, int);

	char	pad00[0x4];
	int	m_4;
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x00535a23
int fn_00535a23_owner::fn_00535a23(int a1, int a2)
{
	fn_00535c7d(m_4, m_8);
	return fn_00535a47(m_4, a1, a2);
}
