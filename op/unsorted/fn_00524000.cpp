// Unit:      unsorted/fn_00524000.cpp
// Functions: 0x00524090 to 0x00524090, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the holder of an array of 0x2d entries of 0xc bytes and their count; each entry is
// built by the constructor at 0x005237a9. Neither the holder's nor the entry's real name is known.
struct fn_005237a9_elem
{
	fn_005237a9_elem();

	char	pad00[0xc];
};

struct fn_00524090_list
{
	fn_005237a9_elem	m_00[0x2d];
	int	m_21c;

	fn_00524090_list();
};

// FUNCTION: STARFLEETOP 0x00524090
fn_00524090_list::fn_00524090_list()
{
	m_21c = 0;
}
