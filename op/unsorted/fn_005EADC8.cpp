// Unit:      unsorted/fn_005EADC8.cpp
// Functions: 0x005eadc8 to 0x005eaf85, 14 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005eae60_owner
{
public:
	void fn_005eae60(int a1);

	char	pad00[0x14];
	int	m_14;
};

// FUNCTION: STARFLEETOP 0x005eae60
void fn_005eae60_owner::fn_005eae60(int a1)
{
	m_14 = a1;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_005eae6a_owner
{
public:
	int * fn_005eae6a();

	char	pad00[0x2c];
	int	m_2c;
};

// FUNCTION: STARFLEETOP 0x005eae6a
int * fn_005eae6a_owner::fn_005eae6a()
{
	return &m_2c;
}
