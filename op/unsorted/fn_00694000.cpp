// Unit:      unsorted/fn_00694000.cpp
// Functions: 0x00694130 to 0x006942f0, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner is unknown; 0x00694290 closes the entry at +0x0c, which moves the next one
// there (the shape of tPagingMechanism::mDeactivate).
class fn_006942d0_owner
{
public:
	void fn_006942d0();
	void fn_00694290( void* entry );

	char	pad00[0xc];
	void*	m_0c;
};

// FUNCTION: STARFLEETOP 0x006942d0
void fn_006942d0_owner::fn_006942d0()
{
	while( m_0c != 0 )
	{
		fn_00694290( m_0c );
	}
}
