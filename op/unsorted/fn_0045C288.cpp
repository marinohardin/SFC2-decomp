// Unit:      unsorted/fn_0045C288.cpp
// Functions: 0x0045c288 to 0x0045cf8a, 19 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0045cb75_owner
{
public:
	int fn_0045cb75(int a1);
	int fn_0045cca4(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0045cb75
int fn_0045cb75_owner::fn_0045cb75(int a1)
{
	return fn_0045cca4(m_8, 1, a1);
}
