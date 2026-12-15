// Unit:      unsorted/fn_005159BE.cpp
// Functions: 0x005159be to 0x005159be, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: a table of 12-byte entries at +0x28 whose first short is read through a 1-based index held
// at +0x25; an index of 0 answers 0. The owner is unknown.
struct fn_005159be_entry
{
	short	m_00;
	char	m_02[10];
};

class fn_005159be_owner
{
public:
	short fn_005159be() const;

	char	pad00[0x25];
	char	m_25;
	char	pad26[2];
	fn_005159be_entry	m_28[4];
};

// FUNCTION: STARFLEETOP 0x005159be
short fn_005159be_owner::fn_005159be() const
{
	signed char index = m_25 - 1;
	if( index < 0 )
		return 0;
	return m_28[index].m_00;
}
