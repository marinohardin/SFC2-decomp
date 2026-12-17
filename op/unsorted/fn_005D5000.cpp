// Unit:      unsorted/fn_005D5000.cpp
// Functions: 0x005d5377 to 0x005d5a0f, 17 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005d58e4_owner
{
public:
	void fn_005d58e4(int a1);

	char	pad00[0x5c];
	int	m_5c;
};

// FUNCTION: STARFLEETOP 0x005d58e4
void fn_005d58e4_owner::fn_005d58e4(int a1)
{
	m_5c = a1;
}
