// Unit:      unsorted/fn_00464000.cpp
// Functions: 0x004645c0 to 0x0046483a, 4 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the type of this global is unknown.
extern char g_0090d558;

// HYPOTHESIS: the owner is unknown; the function answers the address of the global g_0090d558.
// FUNCTION: STARFLEETOP 0x004645c0
char *fn_004645c0()
{
	return &g_0090d558;
}

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_004645c6_owner
{
public:
	int fn_004645c6(int a1);
	int fn_004645d7(int, int, int);

	char	pad00[0x8];
	int	m_8;
};

// FUNCTION: STARFLEETOP 0x004645c6
int fn_004645c6_owner::fn_004645c6(int a1)
{
	return fn_004645d7(m_8, 1, a1);
}
