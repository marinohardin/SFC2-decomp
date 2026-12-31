// Unit:      unsorted/fn_005D47E9.cpp
// Functions: 0x005d47e9 to 0x005d481f, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "Common/Settings.h"

#include "unsorted/tServerSettings.h"










extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d47d3
void fn_005d47d3()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a static member, for its destructor tests a guard byte; the class that declares it is not
// known.
class g_00c388f8_Owner
{
public:
	static std::auto_ptr<tServerSettings> g_00c388f8;	// 0x00c388f8
};

// FUNCTION: STARFLEETOP 0x005d4804
// FUNCTION: STARFLEETOP 0x005d47f8
// FUNCTION: STARFLEETOP 0x005d47e9
std::auto_ptr<tServerSettings> g_00c388f8_Owner::g_00c388f8;

// FUNCTION: STARFLEETOP 0x005d481f
tSettings *fn_005d481f()
{
	if ( g_00c388f8_Owner::g_00c388f8.get() == 0 )
		g_00c388f8_Owner::g_00c388f8 = std::auto_ptr<tServerSettings>( new tServerSettings );
	return g_00c388f8_Owner::g_00c388f8.get();
}
