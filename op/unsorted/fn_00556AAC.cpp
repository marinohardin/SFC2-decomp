// Unit:      unsorted/fn_00556AAC.cpp
// Functions: 0x00556aac to 0x00556fd0, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner is unknown; only the float at +0x28 is read.
class fn_00556aac_owner
{
public:
	float fn_00556aac();

	char	pad00[0x28];
	float	m_28;
};

// FUNCTION: STARFLEETOP 0x00556aac
float fn_00556aac_owner::fn_00556aac()
{
	return m_28;
}
