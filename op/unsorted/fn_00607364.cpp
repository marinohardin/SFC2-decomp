// Unit:      unsorted/fn_00607364.cpp
// Functions: 0x00607364 to 0x00607364, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: a holder with an ownership flag at +0x00 that deletes the object it points to through its
// virtual destructor; the names are unknown.
class fn_00607364_target
{
public:
	virtual ~fn_00607364_target();
};

class fn_00607364_holder
{
public:
	void fn_00607364();

	bool	m_00;
	fn_00607364_target	*m_04;
};

// FUNCTION: STARFLEETOP 0x00607364
void fn_00607364_holder::fn_00607364()
{
	if( m_00 )
		delete m_04;
}
