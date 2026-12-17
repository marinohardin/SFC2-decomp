// Unit:      unsorted/fn_0046995A.cpp
// Functions: 0x0046995a to 0x00469c84, 12 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

// HYPOTHESIS: only the constructor is declared. RTTI gives this class a vtable (0x007b79bc) and a
// destructor, but the initializer registers none; the layout is not established here.
class tTigerQ3Glue
{
public:
	tTigerQ3Glue(); ~tTigerQ3Glue();
};
// FUNCTION: STARFLEETOP 0x00469a78
// FUNCTION: STARFLEETOP 0x00469a6e
tTigerQ3Glue g_0090db70;

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00469aae is not defined in a unit yet.
void fn_00469aae();

// FUNCTION: STARFLEETOP 0x00469aa2
void fn_00469aa2()
{
	atexit(fn_00469aae);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x00469bef is not defined in a unit yet.
void fn_00469bef();

// FUNCTION: STARFLEETOP 0x00469be3
void fn_00469be3()
{
	atexit(fn_00469bef);
}
