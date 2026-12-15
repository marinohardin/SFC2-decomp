// Unit:      unsorted/fn_00551DC3.cpp
// Functions: 0x00551dc3 to 0x00551dc3, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner and the member at +0x10 are unknown; the argument is passed on as one word.
class fn_00551dc3_member
{
public:
	void fn_00551f45(int arg);
};

class fn_00551dc3_owner
{
public:
	void fn_00551dc3(int arg);

	char	pad00[0x10];
	fn_00551dc3_member	m_10;
};

// FUNCTION: STARFLEETOP 0x00551dc3
void fn_00551dc3_owner::fn_00551dc3(int arg)
{
	m_10.fn_00551f45(arg);
}
