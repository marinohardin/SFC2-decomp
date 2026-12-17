// Unit:      unsorted/fn_0052B000.cpp
// Functions: 0x0052b011 to 0x0052b327, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: a global at 0x0096ed60 of an unnamed class; its constructor 0x0052b083 and destructor 0x0052b1f2 are out of line.
class fn_0052b083_Object
{
public:
	fn_0052b083_Object();
	~fn_0052b083_Object();
};
// FUNCTION: STARFLEETOP 0x0052b06d
// FUNCTION: STARFLEETOP 0x0052b063
fn_0052b083_Object g_0096ed60;

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
class fn_0052b31f_owner
{
public:
	void fn_0052b31f();

	char	pad00[0x324];
	int	m_324;
};

// FUNCTION: STARFLEETOP 0x0052b31f
void fn_0052b31f_owner::fn_0052b31f()
{
	m_324 = 0;
}
