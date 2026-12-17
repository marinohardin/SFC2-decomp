// Unit:      unsorted/fn_00456000.cpp
// Functions: 0x00456213 to 0x0045621a, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00456213_owner
{
public:
	char fn_00456213();

	char	pad00[0x90];
	char	m_90;
};

// FUNCTION: STARFLEETOP 0x00456213
char fn_00456213_owner::fn_00456213()
{
	return m_90;
}
