// Unit:      unsorted/fn_006F6000.cpp
// Functions: 0x006f6710 to 0x006f6800, 8 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include "Common/MemberCallback.h"
#include "Common/FunctionCallback.h"
#include <ios>
#include "Common/Timer/HeartbeatTimer.h"

namespace nSwitch { class tSwitchDirectory; }

// The library's destructor.
// MATCH-ONLY: written as a specialization so the body sits in this unit.
// FUNCTION: STARFLEETOP 0x006f6710
template<> std::auto_ptr<tHeartbeatTimer::tHeartbeatTimerData>::~auto_ptr()
{
	if( _Owns )
	{
		delete _Ptr;
	}
}

// MATCH-ONLY: the specialization above is inline, so only this makes the compiler emit it.
template class std::auto_ptr<tHeartbeatTimer::tHeartbeatTimerData>;

template< typename tnResult >
inline tCallback<tnResult>::~tCallback()
{}

// 0x006f6730 is this destructor with ~tCallback inlined into it, the first store
// dropped; the deleting destructor calls it.
// FUNCTION: STARFLEETOP 0x006f6750
// FUNCTION: STARFLEETOP 0x006f6730
template<>
inline tFunctionCallback<long>::~tFunctionCallback()
{}

// MATCH-ONLY: the original unit built this callback, which emitted its vtable and deleting
// destructor here; nothing claimed here constructs one, so an explicit instantiation does it.
template class tFunctionCallback<long>;

// FUNCTION: STARFLEETOP 0x006f6740
template<>
void tFunctionCallback<long>::Callback( long result )
{
	fpFunction( result );
}

extern "C" int atexit(void (*func)(void));

void fn_004bd431();

// HYPOTHESIS: the atexit registration of a global whose initializer is not identified; its
// destructor is the empty one at 0x004bd431.
// FUNCTION: STARFLEETOP 0x006f6790
void fn_006f6790()
{
	atexit( fn_004bd431 );
}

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

// HYPOTHESIS: compiler-made in the original, the atexit destructor of the ios_base::Init object
// at 0x00c7f855; written as a function because its registration above is one.
// FUNCTION: STARFLEETOP 0x006f67d0
void fn_006f67d0()
{
	((std::ios_base::Init*)&g_00c7f855)->~Init();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7f854; its name is not known.
// FUNCTION: STARFLEETOP 0x006f6810
// FUNCTION: STARFLEETOP 0x006f6800
// FUNCTION: STARFLEETOP 0x006f67f0
fn_0074d8ad_Object g_00c7f854;
