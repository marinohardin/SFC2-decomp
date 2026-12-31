// Unit:      unsorted/fn_005CC836.cpp
// Functions: 0x005cc836 to 0x005cc8a2, 2 in op/UNITS.tsv
// Evidence:  marker (functions with no unit or class evidence from an object start the exe shows; original file unknown)
// Profile:   game-release (harness/units.json)

#include "unsorted/fn_005ccab3_entry.h"

// MATCH-ONLY: the original inlines the smart pointer's copy constructor (SmartPtr.h only
// declares it).
template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) :
	tConstSmartPtr<tnPtr>( copy )
{
}

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x005cc82a
void fn_005cc82a()
{
	atexit( fn_004bd431 );
}

// FUNCTION: STARFLEETOP 0x005cc836
fn_005ccab3_entry::fn_005ccab3_entry( tNotify notify_, tSmartPtr<nSwitch::tAddress> address_ ) :
	notify( notify_ ),
	address( address_ )
{
}

// HYPOTHESIS: argument and return types; only the byte result is visible here.
// Neither call site cleans the stack, so both functions are __stdcall.
char __stdcall fn_005476c9(long param_1);

// FUNCTION: STARFLEETOP 0x005cc8a2
bool __stdcall fn_005cc8a2(long param_1)
{
	return fn_005476c9(param_1) ? true : false;
}
