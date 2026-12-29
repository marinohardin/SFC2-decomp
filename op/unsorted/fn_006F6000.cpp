// Unit:      unsorted/fn_006F6000.cpp
// Functions: 0x006f6710 to 0x006f6800, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "Common/MemberCallback.h"
#include "Common/FunctionCallback.h"

namespace nSwitch { class tSwitchDirectory; }

template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

// HYPOTHESIS: 0x006f6730 is this destructor with ~tCallback inlined into it, the first store
// dropped; the deleting destructor calls it.
// FUNCTION: STARFLEETOP 0x006f6750
// FUNCTION: STARFLEETOP 0x006f6730
template<>
inline tMemberCallback<nSwitch::tSwitchDirectory,long>::~tMemberCallback()
{}

// MATCH-ONLY: the original unit built this callback, which emitted its vtable and deleting
// destructor here; nothing claimed here constructs one, so an explicit instantiation does it.
template class tMemberCallback<nSwitch::tSwitchDirectory,long>;

// FUNCTION: STARFLEETOP 0x006f6740
template<>
void tFunctionCallback<long>::Callback( long result )
{
	fpFunction( result );
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global of an unnamed class at 0x00c7f855; its name is not known.
// FUNCTION: STARFLEETOP 0x006f67b0
fn_0074d41f_Object g_00c7f855;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x006f67d0 is not defined in a unit yet.
void fn_006f67d0();

// FUNCTION: STARFLEETOP 0x006f67c0
void fn_006f67c0()
{
	atexit(fn_006f67d0);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f854; its name is not known.
// FUNCTION: STARFLEETOP 0x006f6800
// FUNCTION: STARFLEETOP 0x006f67f0
fn_0074d8ad_Object g_00c7f854;
