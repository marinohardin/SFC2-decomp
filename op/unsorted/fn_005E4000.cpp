// Unit:      unsorted/fn_005E4000.cpp
// Functions: 0x005e48be to 0x005e48be, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the member at +0x50 is a table whose lookup (0x0053a6a3) takes a key by address and
// returns the slot to write.
class fn_005e48be_table
{
public:
	int *fn_0053a6a3(int *key);
};

class fn_005e48be_owner
{
public:
	void fn_005e48be(int key, int value);

	char	pad00[0x50];
	fn_005e48be_table	m_50;
};

// FUNCTION: STARFLEETOP 0x005e48be
void fn_005e48be_owner::fn_005e48be(int key, int value)
{
	*m_50.fn_0053a6a3(&key) = value;
}
