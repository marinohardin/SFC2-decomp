// Unit:      unsorted/fn_005C6000.cpp
// Functions: 0x005c60e8 to 0x005c64b0, 10 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include "Switch/Switch.h"
#include "unsorted/fn_005c6e0f_entry.h"

extern "C" int atexit(void (*func)(void));

// MATCH-ONLY: inline in the SDK's header; the original expands them here.
template< typename tnPtr >
inline tConstSmartPtr<tnPtr>::tConstSmartPtr() : fObject( NULL )
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr()
{
}

template< typename tnPtr >
inline tSmartPtr<tnPtr>::tSmartPtr( const tSmartPtr<tnPtr>& copy ) : tConstSmartPtr<tnPtr>( copy )
{
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c63d2
void fn_005c63d2()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c63de
void fn_005c63de()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005c63ea
void fn_005c63ea()
{
	atexit(fn_004bd431);
}

// FUNCTION: STARFLEETOP 0x005c6406
fn_005c6e0f_entry::fn_005c6e0f_entry( const nSwitch::tUniqueName& relay, int32u turns ) :
	name( relay ),
	field_34( turns )
{
	address = nSwitch::tSwitch::fn_00713b20()->fn_00713fd0( name ).Get();
}

// FUNCTION: STARFLEETOP 0x005c648c
tSmartPtr<nSwitch::tAddress> fn_005c6e0f_entry::fn_005c648c()
{
	return address;
}
