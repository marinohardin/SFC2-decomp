// Unit:      unsorted/fn_00551CED.cpp
// Functions: 0x00551ced to 0x00551ced, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner and the argument's type are unknown; the member copies three fields of the
// argument (a word, a byte and a word) into its own members at +0x1c.
struct fn_00551ced_arg
{
	int	m_00;
	int	m_04;
	char	m_08;
	int	m_0c;
};

class fn_00551ced_owner
{
public:
	void fn_00551ced( const fn_00551ced_arg &arg );

	char	pad00[0x1c];
	int	m_1c;
	char	m_20;
	int	m_24;
};

// FUNCTION: STARFLEETOP 0x00551ced
void fn_00551ced_owner::fn_00551ced( const fn_00551ced_arg &arg )
{
	m_1c = arg.m_04;
	m_20 = arg.m_08;
	m_24 = arg.m_0c;
}
