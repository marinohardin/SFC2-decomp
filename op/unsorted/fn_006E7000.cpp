// Unit:      unsorted/fn_006E7000.cpp
// Functions: 0x006e7160 to 0x006e7d90, 9 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: a download with the status of its reply at +0x110; the class is not known.
class fn_006e7ac0_object
{
public:
	void fn_006e7220();
	void fn_006e7910();
	void fn_006e7ac0();

	char m_00[0x110];
	int m110;
};

// A reply with status 301 or 302 goes its own way.
// FUNCTION: STARFLEETOP 0x006e7ac0
void fn_006e7ac0_object::fn_006e7ac0()
{
	if( m110 == 301 || m110 == 302 )
		fn_006e7910();
	else
		fn_006e7220();
}
