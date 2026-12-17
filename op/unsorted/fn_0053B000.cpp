// Unit:      unsorted/fn_0053B000.cpp
// Functions: 0x0053b2bc to 0x0053bf12, 18 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0053bc45_owner
{
public:
	int fn_0053bc45(int a1);
	int fn_0053bcbe(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0053bc45
int fn_0053bc45_owner::fn_0053bc45(int a1)
{
	return fn_0053bcbe(m_8, 1, a1);
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0053bc56_owner
{
public:
	int fn_0053bc56(int a1);
	int fn_0053bf12(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x0053bc56
int fn_0053bc56_owner::fn_0053bc56(int a1)
{
	return fn_0053bf12(m_8, 1, a1);
}
