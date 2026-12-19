// Placeholder written by tools/units.py. Delete this block when the unit's first
// function lands; the generator never touches a file with content.
// Unit:      unsorted/fn_0043D96B.cpp
// Functions: 0x0043d96b to 0x0043d96b, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner is unknown; the function resets four members and clamps m_68 to zero.
class fn_0043d96b_owner
{
public:
	void fn_0043d96b();

	char	pad00[0x58];
	int		m_58;
	int		m_5c;
	float	m_60;
	int		m_64;
	float	m_68;
	char	pad6c[0x8];
	int		m_74;
};

// FUNCTION: STARFLEETOP 0x0043d96b
void fn_0043d96b_owner::fn_0043d96b()
{
	m_60 = 0.0f;
	m_74 = 0;
	m_58 = 0;
	m_5c = 0;
	if( m_68 > 0.0f )
		m_68 = 0.0f;
}
