// Unit:      unsorted/fn_00591764.cpp
// Functions: 0x00591764 to 0x00591768, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00591764_owner
{
public:
	int * fn_00591764();

	char	pad00[0x30];
	int	m_30;
};

// FUNCTION: STARFLEETOP 0x00591764
int * fn_00591764_owner::fn_00591764()
{
	return &m_30;
}
