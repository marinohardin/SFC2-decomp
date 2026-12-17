// Unit:      unsorted/fn_006CD000.cpp
// Functions: 0x006cd070 to 0x006cdfe0, 28 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006cdd20_owner
{
public:
	void fn_006cdd20(char a1);

	char	pad00[0x3c];
	char	m_3c;
};

// FUNCTION: STARFLEETOP 0x006cdd20
void fn_006cdd20_owner::fn_006cdd20(char a1)
{
	m_3c = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006cdd30_owner
{
public:
	char fn_006cdd30();

	char	pad00[0x3c];
	char	m_3c;
};

// FUNCTION: STARFLEETOP 0x006cdd30
char fn_006cdd30_owner::fn_006cdd30()
{
	return m_3c;
}
