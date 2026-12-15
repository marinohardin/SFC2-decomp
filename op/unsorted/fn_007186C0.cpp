// Unit:      unsorted/fn_007186C0.cpp
// Functions: 0x007186c0 to 0x007186e0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
// HYPOTHESIS: a record of a byte, a short and a word, built by the constructor, and a holder that
// deletes the object it points to through its virtual destructor. Neither name is known.
class fn_007186c0_record
{
public:
	fn_007186c0_record( char a, short b, int c );

	char	m_00;
	short	m_02;
	int	m_04;
};

class fn_007186e0_holder
{
public:
	void fn_007186e0();

	char	pad00[4];
	class fn_007186e0_target	*m_04;
};

class fn_007186e0_target
{
public:
	virtual ~fn_007186e0_target();
};

// FUNCTION: STARFLEETOP 0x007186c0
fn_007186c0_record::fn_007186c0_record( char a, short b, int c )
	: m_00( a ), m_02( b ), m_04( c )
{
}

// FUNCTION: STARFLEETOP 0x007186e0
void fn_007186e0_holder::fn_007186e0()
{
	delete m_04;
}
