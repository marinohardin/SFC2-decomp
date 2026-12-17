// Unit:      unsorted/tHelmOfficerSystem.cpp
// Functions: 0x0043b959 to 0x0043c076, 18 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043bb7d_owner
{
public:
	void fn_0043bb7d(int a1);

	char	pad00[0x140];
	int	m_140;
};

// FUNCTION: STARFLEETOP 0x0043bb7d
void fn_0043bb7d_owner::fn_0043bb7d(int a1)
{
	m_140 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0043bb8a_owner
{
public:
	int fn_0043bb8a();

	char	pad00[0x140];
	int	m_140;
};

// FUNCTION: STARFLEETOP 0x0043bb8a
int fn_0043bb8a_owner::fn_0043bb8a()
{
	return m_140;
}
