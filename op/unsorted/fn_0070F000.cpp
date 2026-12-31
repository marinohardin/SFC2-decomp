// Unit:      unsorted/fn_0070F000.cpp
// Functions: 0x0070f310 to 0x0070f320, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include <memory>

// HYPOTHESIS: the owner and the element are unknown. The atexit destructor of 0x00c7fcb8 runs once behind a
// guard bit, the shape VC6 gives a static data member, so the auto_ptr is one here.
class fn_0070f310_elem
{
public:
	virtual ~fn_0070f310_elem();
};

class fn_0070f310_owner
{
public:
	static std::auto_ptr<fn_0070f310_elem> g_00c7fcb8;
};

// FUNCTION: STARFLEETOP 0x0070f330
// FUNCTION: STARFLEETOP 0x0070f320
// FUNCTION: STARFLEETOP 0x0070f310
std::auto_ptr<fn_0070f310_elem> fn_0070f310_owner::g_00c7fcb8;
