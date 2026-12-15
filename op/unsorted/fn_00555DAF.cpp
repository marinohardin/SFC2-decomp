// Unit:      unsorted/fn_00555DAF.cpp
// Functions: 0x00555daf to 0x00555daf, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner and the argument's type are unknown; the member copies three fields of the
// argument (a word, a byte and a word) into its own members at +0x14.
struct fn_00555daf_arg
{
	int	m_00;
	int	m_04;
	char	m_08;
	int	m_0c;
};

class fn_00555daf_owner
{
public:
	void fn_00555daf( const fn_00555daf_arg &arg );

	char	pad00[0x14];
	int	m_14;
	char	m_18;
	int	m_1c;
};

// FUNCTION: STARFLEETOP 0x00555daf
void fn_00555daf_owner::fn_00555daf( const fn_00555daf_arg &arg )
{
	m_14 = arg.m_04;
	m_18 = arg.m_08;
	m_1c = arg.m_0c;
}
