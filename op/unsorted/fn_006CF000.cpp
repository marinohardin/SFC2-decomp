// Unit:      unsorted/fn_006CF000.cpp
// Functions: 0x006cf0e0 to 0x006cff90, 31 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006cf770_owner
{
public:
	char fn_006cf770();

	char	pad00[0x10];
	char	m_10;
};

// FUNCTION: STARFLEETOP 0x006cf770
char fn_006cf770_owner::fn_006cf770()
{
	return m_10;
}
