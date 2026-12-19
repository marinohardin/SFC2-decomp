// Unit:      unsorted/fn_006FDB20.cpp
// Functions: 0x006fdb20 to 0x006fdb30, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c7f8b8;
extern int g_00c7f8bc;

class fn_006fdb20_owner
{
public:
	void fn_006fdb20();
};

// FUNCTION: STARFLEETOP 0x006fdb20
void fn_006fdb20_owner::fn_006fdb20()
{
	g_00c7f8b8 = 0;
	g_00c7f8bc = 0;
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the function it registers (0x006fdb40) is not defined in a unit yet.
void fn_006fdb40();

// FUNCTION: STARFLEETOP 0x006fdb30
void fn_006fdb30()
{
	atexit(fn_006fdb40);
}
