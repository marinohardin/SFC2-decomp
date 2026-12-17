// Unit:      unsorted/fn_0068E3F0.cpp
// Functions: 0x0068e3f0 to 0x0068edd0, 15 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0068edd0_owner
{
public:
	int * fn_0068edd0();

	char	pad00[0x28];
	int	m_28;
};

// FUNCTION: STARFLEETOP 0x0068edd0
int * fn_0068edd0_owner::fn_0068edd0()
{
	return &m_28;
}
