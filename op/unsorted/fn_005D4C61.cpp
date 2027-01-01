// Unit:      unsorted/fn_005D4C61.cpp
// Functions: 0x005d4c61 to 0x005d4c97, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "Common/Thread/ThreadState.h"

// The class is in unsorted/tSFCThreadState.h; empty lines keep the line numbers.
#include "unsorted/tSFCThreadState.h"






extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d4c4b
void fn_005d4c4b()
{
	atexit( fn_004bd431 );
}

// HYPOTHESIS: a static member, for its destructor tests a guard byte; the class that declares it is not
// known.
class g_00c38918_Owner
{
public:
	static std::auto_ptr<tSFCThreadState> g_00c38918;	// 0x00c38918
};

// FUNCTION: STARFLEETOP 0x005d4c7c
// FUNCTION: STARFLEETOP 0x005d4c70
// FUNCTION: STARFLEETOP 0x005d4c61
std::auto_ptr<tSFCThreadState> g_00c38918_Owner::g_00c38918;

// FUNCTION: STARFLEETOP 0x005d4c97
tThreadState *fn_005d4c97()
{
	if ( g_00c38918_Owner::g_00c38918.get() == 0 )
		g_00c38918_Owner::g_00c38918 = std::auto_ptr<tSFCThreadState>( new tSFCThreadState );
	return g_00c38918_Owner::g_00c38918.get();
}
