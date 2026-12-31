// Unit:      unsorted/fn_005D4C61.cpp
// Functions: 0x005d4c61 to 0x005d4c97, 3 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include <memory>
#include "Common/Thread/ThreadState.h"

// The class is in unsorted/tSFCThreadState.h; empty lines keep the line numbers.
#include "unsorted/tSFCThreadState.h"






#include "unsorted/fn_00607364_holder.h"

// HYPOTHESIS: the owner and the callees are unknown; the shape is the only evidence.
extern char g_00c38910;
extern char g_00c38918;
extern int g_00c3891c;

class fn_005d4c61_owner
{
public:
	void fn_005d4c61();
};

extern "C" int atexit( void (*func)( void ) );
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005d4c4b
void fn_005d4c4b()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005d4c61
void fn_005d4c61_owner::fn_005d4c61()
{
	g_00c38918 = 0;
	g_00c3891c = 0;
}

extern "C" int atexit( void (*func)( void ) );

// HYPOTHESIS: the atexit registration of a global; its destructor is below.
void fn_005d4c7c();

// FUNCTION: STARFLEETOP 0x005d4c70
void fn_005d4c70()
{
	atexit( fn_005d4c7c );
}

// HYPOTHESIS: the atexit destructor the compiler makes for a static auto_ptr member (hence the guard
// byte); written out because the initializer and registration above are claimed as functions.
// FUNCTION: STARFLEETOP 0x005d4c7c
void fn_005d4c7c()
{
	if ( !( g_00c38910 & 1 ) )
	{
		g_00c38910 |= 1;
		reinterpret_cast<fn_00607364_holder *>( &g_00c38918 )->fn_00607364();
	}
}

// HYPOTHESIS: the two globals above are one std::auto_ptr (owner flag, then the pointer).
// FUNCTION: STARFLEETOP 0x005d4c97
tThreadState *fn_005d4c97()
{
	if ( reinterpret_cast<std::auto_ptr<tSFCThreadState> &>( g_00c38918 ).get() == 0 )
		reinterpret_cast<std::auto_ptr<tSFCThreadState> &>( g_00c38918 ) = std::auto_ptr<tSFCThreadState>( new tSFCThreadState );
	return reinterpret_cast<std::auto_ptr<tSFCThreadState> &>( g_00c38918 ).get();
}
