// Unit:      unsorted/fn_005D47E9.cpp
// Functions: 0x005d47e9 to 0x005d481f, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "Common/Settings.h"

#include "unsorted/tServerSettings.h"










extern "C" int atexit(void (*func)(void));
#include "unsorted/fn_00607364_holder.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c388f0;
extern char g_00c388f8;
extern int g_00c388fc;

class fn_005d47e9_owner
{
public:
	void fn_005d47e9();
};

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d47d3
void fn_005d47d3()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005d47e9
void fn_005d47e9_owner::fn_005d47e9()
{
	g_00c388f8 = 0;
	g_00c388fc = 0;
}

// HYPOTHESIS: the atexit registration of a global; its destructor is below.
void fn_005d4804();

// FUNCTION: STARFLEETOP 0x005d47f8
void fn_005d47f8()
{
	atexit(fn_005d4804);
}

// HYPOTHESIS: the atexit destructor the compiler makes for a static auto_ptr member (hence the guard
// byte); written out because the initializer and registration above are claimed as functions.
// FUNCTION: STARFLEETOP 0x005d4804
void fn_005d4804()
{
	if ( !( g_00c388f0 & 1 ) )
	{
		g_00c388f0 |= 1;
		reinterpret_cast<fn_00607364_holder *>( &g_00c388f8 )->fn_00607364();
	}
}

// HYPOTHESIS: the two globals above are one std::auto_ptr (owner flag, then the pointer).
// FUNCTION: STARFLEETOP 0x005d481f
tSettings *fn_005d481f()
{
	if ( reinterpret_cast<std::auto_ptr<tServerSettings> &>( g_00c388f8 ).get() == 0 )
		reinterpret_cast<std::auto_ptr<tServerSettings> &>( g_00c388f8 ) = std::auto_ptr<tServerSettings>( new tServerSettings );
	return reinterpret_cast<std::auto_ptr<tServerSettings> &>( g_00c388f8 ).get();
}
