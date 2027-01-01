// Unit:      unsorted/fn_005D3B25.cpp
// Functions: 0x005d3b25 to 0x005d3b34, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include <stdlib.h>

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d3b0f
void fn_005d3b0f()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: the owner and the element are unknown. The atexit destructor of 0x00c388e8 runs once behind a
// guard bit, the shape VC6 gives a static data member, so the auto_ptr is one here.
class fn_005d3b25_elem
{
public:
	virtual ~fn_005d3b25_elem();
};

class fn_005d3b25_owner
{
public:
	static std::auto_ptr<fn_005d3b25_elem> g_00c388e8;
};

// FUNCTION: STARFLEETOP 0x005d3b40
// FUNCTION: STARFLEETOP 0x005d3b34
// FUNCTION: STARFLEETOP 0x005d3b25
std::auto_ptr<fn_005d3b25_elem> fn_005d3b25_owner::g_00c388e8;
