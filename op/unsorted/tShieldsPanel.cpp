// Unit:      unsorted/tShieldsPanel.cpp
// Functions: 0x00491c91 to 0x00491e66, 6 in op/UNITS.tsv
// Evidence:  class (functions of this class outside every evidenced unit; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_00491e52_objmc
{
public:
	int fn_004bef1a();
};

class fn_00491e52_owner
{
public:
	int fn_00491e52();
	int fn_00491d91();

	char	pad00[0xc];
	fn_00491e52_objmc *	m_c;
};

// FUNCTION: STARFLEETOP 0x00491e52
int fn_00491e52_owner::fn_00491e52()
{
	m_c->fn_004bef1a();
	return fn_00491d91();
}
