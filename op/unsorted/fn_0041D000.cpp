// Unit:      unsorted/fn_0041D000.cpp
// Functions: 0x0041d396 to 0x0041d396, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner is unknown; the dword at +0x1bc is a count and 0x20 means full.
class fn_0041d396_owner
{
public:
	bool fn_0041d396();

	char	pad00[0x1bc];
	int	m_1bc;
};

// FUNCTION: STARFLEETOP 0x0041d396
bool fn_0041d396_owner::fn_0041d396()
{
	bool full = m_1bc == 0x20;
	return full;
}
