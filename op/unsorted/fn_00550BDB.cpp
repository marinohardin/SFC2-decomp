// Unit:      unsorted/fn_00550BDB.cpp
// Functions: 0x00550bdb to 0x00550bdb, 1 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)
// HYPOTHESIS: the owner and the member at +0x10 are unknown; the argument is passed on as one word.
class fn_00550bdb_member
{
public:
	void fn_0053edc7(int arg);
};

class fn_00550bdb_owner
{
public:
	void fn_00550bdb(int arg);

	char	pad00[0x10];
	fn_00550bdb_member	m_10;
};

// FUNCTION: STARFLEETOP 0x00550bdb
void fn_00550bdb_owner::fn_00550bdb(int arg)
{
	m_10.fn_0053edc7(arg);
}
