// Unit:      unsorted/fn_0051A000.cpp
// Functions: 0x0051a009 to 0x0051a009, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the holder of an array of 0x20 entries of 0x14 bytes and their count; each entry is
// built by the constructor at 0x0051872f. Neither the holder's nor the entry's real name is known.
struct fn_0051872f_elem
{
	fn_0051872f_elem();

	char	pad00[0x14];
};

struct fn_0051a009_list
{
	fn_0051872f_elem	m_00[0x20];
	int	m_280;

	fn_0051a009_list();
};

// FUNCTION: STARFLEETOP 0x0051a009
fn_0051a009_list::fn_0051a009_list()
{
	m_280 = 0;
}
