// Unit:      unsorted/fn_0054D000.cpp
// Functions: 0x0054d080 to 0x0054d080, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner and the member at +0x18 are unknown; the argument is passed on as one word.
class fn_0054d080_member
{
public:
	void fn_005b69b0(int arg);
};

class fn_0054d080_owner
{
public:
	void fn_0054d080(int arg);

	char	pad00[0x18];
	fn_0054d080_member	m_18;
};

// FUNCTION: STARFLEETOP 0x0054d080
void fn_0054d080_owner::fn_0054d080(int arg)
{
	m_18.fn_005b69b0(arg);
}
