// Unit:      unsorted/fn_00553928.cpp
// Functions: 0x00553928 to 0x00553928, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the member at +0x18 takes two dwords of the argument.
struct fn_00553928_arg
{
	int	m_00;
	int	m_04;
	int	m_08;
};

class fn_00553928_member
{
public:
	void fn_0053f46d(int a, int b);
};

class fn_00553928_owner
{
public:
	void fn_00553928(const fn_00553928_arg &arg);

	char	pad00[0x18];
	fn_00553928_member	m_18;
};

// FUNCTION: STARFLEETOP 0x00553928
void fn_00553928_owner::fn_00553928(const fn_00553928_arg &arg)
{
	m_18.fn_0053f46d(arg.m_04, arg.m_08);
}
