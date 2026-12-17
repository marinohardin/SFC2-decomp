// Unit:      unsorted/fn_004C5000.cpp
// Functions: 0x004c560c to 0x004c5615, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004c560c_owner
{
public:
	void fn_004c560c();

	char	pad00[0x8];
	int	m_8;
	char	m_c;
};

// FUNCTION: STARFLEETOP 0x004c560c
void fn_004c560c_owner::fn_004c560c()
{
	m_8 = 0;
	m_c = 0;
}
