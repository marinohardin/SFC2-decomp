// Unit:      unsorted/fn_006EE000.cpp
// Functions: 0x006ee2e0 to 0x006eefc0, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006eedf0_owner
{
public:
	char fn_006eedf0();

	char	pad00[0x1a0];
	char	m_1a0;
};

// FUNCTION: STARFLEETOP 0x006eedf0
char fn_006eedf0_owner::fn_006eedf0()
{
	return m_1a0;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006eee00_owner
{
public:
	char fn_006eee00();

	char	pad00[0x1a1];
	char	m_1a1;
};

// FUNCTION: STARFLEETOP 0x006eee00
char fn_006eee00_owner::fn_006eee00()
{
	return m_1a1;
}

// HYPOTHESIS: a counted byte buffer, the count in the byte before the data; the owner is unknown.
class fn_006eef80_object
{
public:
	void fn_006eef80();

	int				field_0;
	unsigned char*	field_4;
	int				field_8;
	int				field_c;
};

// FUNCTION: STARFLEETOP 0x006eef80
void fn_006eef80_object::fn_006eef80()
{
	if (field_4)
	{
		unsigned char* block = field_4 - 1;
		if (field_4[-1] != 0)
			--*block;
		else
			operator delete( block );
	}
	field_4 = 0;
	field_8 = 0;
	field_c = 0;
}
