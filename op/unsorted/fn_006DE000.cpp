// Unit:      unsorted/fn_006DE000.cpp
// Functions: 0x006de0c0 to 0x006deef0, 25 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_006de910_owner
{
public:
	void fn_006de910(int a1, int a2, int a3);
	unsigned int fn_006de940();
	unsigned int fn_006de970();
	unsigned int fn_006e0920();

	char	pad00[0x2c];
	int	m_2c;
	char	pad30[0x60];
	// HYPOTHESIS: unsigned, from the compare in 0x006de940 and 0x006de970
	unsigned int	m_90;
	unsigned int	m_94;
	int	m_98;
};

// FUNCTION: STARFLEETOP 0x006de910
void fn_006de910_owner::fn_006de910(int a1, int a2, int a3)
{
	m_90 = a1;
	m_94 = a2;
	m_98 = a3;
}

// HYPOTHESIS: same class as 0x006de910, which writes these two members
// FUNCTION: STARFLEETOP 0x006de940
unsigned int fn_006de910_owner::fn_006de940()
{
	unsigned int limit = m_90;
	if (m_2c != 1 && fn_006e0920() < limit)
		return fn_006e0920();
	return limit;
}

// FUNCTION: STARFLEETOP 0x006de970
unsigned int fn_006de910_owner::fn_006de970()
{
	unsigned int limit = m_94;
	if (m_2c != 1 && fn_006e0920() < limit)
		return fn_006e0920();
	return limit;
}
