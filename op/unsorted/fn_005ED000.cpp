// Unit:      unsorted/fn_005ED000.cpp
// Functions: 0x005ed3af to 0x005ed7ac, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005ed4c3_owner
{
public:
	char fn_005ed4c3();

	char	pad00[0x154];
	char	m_154;
};

// FUNCTION: STARFLEETOP 0x005ed4c3
char fn_005ed4c3_owner::fn_005ed4c3()
{
	return m_154;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005ed4ca_owner
{
public:
	char fn_005ed4ca();

	char	pad00[0x1a4];
	char	m_1a4;
};

// FUNCTION: STARFLEETOP 0x005ed4ca
char fn_005ed4ca_owner::fn_005ed4ca()
{
	return m_1a4;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005ed4d1_owner
{
public:
	void fn_005ed4d1();

	char	pad00[0x1a4];
	char	m_1a4;
};

// FUNCTION: STARFLEETOP 0x005ed4d1
void fn_005ed4d1_owner::fn_005ed4d1()
{
	m_1a4 = 0;
}
