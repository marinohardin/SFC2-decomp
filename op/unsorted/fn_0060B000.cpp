// Unit:      unsorted/fn_0060B000.cpp
// Functions: 0x0060b38c to 0x0060b529, 13 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c3a698;
extern int g_00c3a69c;

class fn_0060b3be_owner
{
public:
	void fn_0060b3be();
};

// FUNCTION: STARFLEETOP 0x0060b3be
void fn_0060b3be_owner::fn_0060b3be()
{
	g_00c3a698 = 0;
	g_00c3a69c = 0;
}

// HYPOTHESIS: an unnamed class; only its destructor at 0x0060b464 is used here.
class fn_0060b464_object
{
public:
	~fn_0060b464_object();
};

// HYPOTHESIS: the layout and body of fn_005ef80b_holder (0x005ef80b), those of std::auto_ptr.
class fn_0060b529_holder
{
public:
	void fn_0060b529();

	bool m_owns;
	fn_0060b464_object* m_ptr;
};

// FUNCTION: STARFLEETOP 0x0060b529
void fn_0060b529_holder::fn_0060b529()
{
	if (m_owns)
		delete m_ptr;
}
