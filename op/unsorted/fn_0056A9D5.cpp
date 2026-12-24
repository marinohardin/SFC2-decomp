// Unit:      unsorted/fn_0056A9D5.cpp
// Functions: 0x0056a9d5 to 0x0056ad13, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a vector-like class (first at 4, last at 8, end at 0xc) of 0xa8-byte elements with a
// virtual destructor; this member is its tidy. The names are placeholders.
class fn_0056ad13_elem
{
public:
	virtual ~fn_0056ad13_elem();

	char m_04[0xa4];
};

class fn_0056ad13_owner
{
public:
	void fn_0056ad13();

	long m_00;
	fn_0056ad13_elem *m_04;
	fn_0056ad13_elem *m_08;
	fn_0056ad13_elem *m_0c;
};

// FUNCTION: STARFLEETOP 0x0056ad13
void fn_0056ad13_owner::fn_0056ad13()
{
	fn_0056ad13_elem *last = m_08;
	fn_0056ad13_elem *first = m_04;
	for ( ; first != last; ++first )
		first->~fn_0056ad13_elem();
	operator delete( m_04 );
	m_04 = 0;
	m_08 = 0;
	m_0c = 0;
}
