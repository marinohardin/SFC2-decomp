// Unit:      unsorted/fn_00538C01.cpp
// Functions: 0x00538c01 to 0x00538c23, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: a one-word value built from two halves held at +0x0c and +0x10 of the owner; the names
// are unknown.
class fn_00538c23_value
{
public:
	fn_00538c23_value( int word );

	int	m_00;
};

class fn_00538c01_owner
{
public:
	fn_00538c23_value fn_00538c01() const;

	char	pad00[0x0c];
	int	m_0c;
	int	m_10;
};

// FUNCTION: STARFLEETOP 0x00538c01
fn_00538c23_value fn_00538c01_owner::fn_00538c01() const
{
	return fn_00538c23_value( ( m_0c << 16 ) | ( m_10 & 0xffff ) );
}

// FUNCTION: STARFLEETOP 0x00538c23
fn_00538c23_value::fn_00538c23_value( int word )
	: m_00( word )
{
}
