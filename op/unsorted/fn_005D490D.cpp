// Unit:      unsorted/fn_005D490D.cpp
// Functions: 0x005d490d to 0x005d4943, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "unsorted/tServerStats.h"

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d48f7
void fn_005d48f7()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a static member, for its destructor tests a guard byte; the class that declares it is not
// known.
class g_00c38908_Owner
{
public:
	static std::auto_ptr<tServerStats> g_00c38908;	// 0x00c38908
};

// FUNCTION: STARFLEETOP 0x005d4928
// FUNCTION: STARFLEETOP 0x005d491c
// FUNCTION: STARFLEETOP 0x005d490d
std::auto_ptr<tServerStats> g_00c38908_Owner::g_00c38908;

// FUNCTION: STARFLEETOP 0x005d4943
tServerStats *fn_005d4943()
{
	if ( g_00c38908_Owner::g_00c38908.get() == 0 )
		g_00c38908_Owner::g_00c38908 = std::auto_ptr<tServerStats>( new tServerStats );
	return g_00c38908_Owner::g_00c38908.get();
}
