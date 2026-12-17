// Unit:      unsorted/fn_006DE000.cpp
// Functions: 0x006de0c0 to 0x006deef0, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006de910_owner
{
public:
	void fn_006de910(int a1, int a2, int a3);

	char	pad00[0x90];
	int	m_90;
	int	m_94;
	int	m_98;
};

// FUNCTION: STARFLEETOP 0x006de910
void fn_006de910_owner::fn_006de910(int a1, int a2, int a3)
{
	m_90 = a1;
	m_94 = a2;
	m_98 = a3;
}
