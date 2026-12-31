// Unit:      unsorted/fn_005D490D.cpp
// Functions: 0x005d490d to 0x005d4943, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "unsorted/tServerStats.h"

#include "unsorted/fn_00607364_holder.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c38900;
extern char g_00c38908;
extern int g_00c3890c;

class fn_005d490d_owner
{
public:
	void fn_005d490d();
};

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d48f7
void fn_005d48f7()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005d490d
void fn_005d490d_owner::fn_005d490d()
{
	g_00c38908 = 0;
	g_00c3890c = 0;
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; its destructor is below.
void fn_005d4928();

// FUNCTION: STARFLEETOP 0x005d491c
void fn_005d491c()
{
	atexit(fn_005d4928);
}

// HYPOTHESIS: the atexit destructor the compiler makes for a static auto_ptr member (hence the guard
// byte); written out because the initializer and registration above are claimed as functions.
// FUNCTION: STARFLEETOP 0x005d4928
void fn_005d4928()
{
	if ( !( g_00c38900 & 1 ) )
	{
		g_00c38900 |= 1;
		reinterpret_cast<fn_00607364_holder *>( &g_00c38908 )->fn_00607364();
	}
}

// HYPOTHESIS: the two globals above are one std::auto_ptr (owner flag, then the pointer).
// FUNCTION: STARFLEETOP 0x005d4943
tServerStats *fn_005d4943()
{
	if ( reinterpret_cast<std::auto_ptr<tServerStats> &>( g_00c38908 ).get() == 0 )
		reinterpret_cast<std::auto_ptr<tServerStats> &>( g_00c38908 ) = std::auto_ptr<tServerStats>( new tServerStats );
	return reinterpret_cast<std::auto_ptr<tServerStats> &>( g_00c38908 ).get();
}
