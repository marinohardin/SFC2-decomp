// Unit:      unsorted/fn_004ADDAF.cpp
// Functions: 0x004addaf to 0x004ade17, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004addff_owner
{
public:
	void fn_004addff(int a1, int a2, int a3);

	char	pad00[0x8];
	int	m_8;
	int	m_c;
	int	m_10;
};

// FUNCTION: STARFLEETOP 0x004addff
void fn_004addff_owner::fn_004addff(int a1, int a2, int a3)
{
	m_8 = a1;
	m_c = a2;
	m_10 = a3;
}
