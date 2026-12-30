// Unit:      unsorted/fn_007197C0.cpp
// Functions: 0x007197c0 to 0x007198a0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define INTERLOCKED_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: 0x005d8ee4, claimed in unsorted/fn_005D8000.cpp
#define OBJECT_007197C0_OPTEX fn_004296c8_optex	// MATCH-ONLY: the destructor expands ~tOptex
#define OBJECT_007197C0_FLAG fn_007197c0_flag	// MATCH-ONLY: and ~tInterlockedScalar<bool>
#include "Common/Thread/Thread.h"
#include "Common/Thread/ThreadState.h"
#include "unsorted/fn_00429a18_guard.h"
#include "unsorted/fn_00719a70_optex.h"

// MATCH-ONLY: tInterlockedScalar<bool> under a name of its own, with its vftable stored by address. The
// constructor and the destructor below expand its members; under the SDK's name the unit emits copies of
// ~tInterlockedScalar<bool> and the deleting destructor, which the game kept built for size (0x005d8ee4,
// 0x005d8ec8).
extern const void* const g_007b4adc[];
class __declspec( novtable ) fn_007197c0_flag : public tInterlockedType<bool>
{
public:
	fn_007197c0_flag() : tInterlockedType<bool>( false )
	{
		*reinterpret_cast< const void* const** >( this ) = g_007b4adc;
	}
	~fn_007197c0_flag()
	{
	}
};

#include "unsorted/tObject_007197c0.h"

class fn_007134c0_Object;
fn_007134c0_Object* dc_GetSwitchThreadState();

// MATCH-ONLY: the destructor below expands the SDK's inline member.
template<> inline tInterlockedScalar<short>::~tInterlockedScalar()
{
}

// MATCH-ONLY: the cast undoes the placeholder type 0x007134c0 is declared with; what it returns is
// the switch's tThreadState (unsorted/fn_00713000.cpp).
// FUNCTION: STARFLEETOP 0x007197c0
nSwitch::tObject_007197c0::tObject_007197c0( int32u arg, int16 id, tConstSmartPtr<tRefCount> object ) :
	field_00( ( (tThreadState*)dc_GetSwitchThreadState() )->DefaultThreadObjectUse() ),
	field_74( NULL )
{
	fn_00719ad0( arg, id, object );
}

// HYPOTHESIS: every byte agrees; what the harness counts as different is the name of the second call,
// the library's copy of tOptex::Leave (unsorted/fn_00719a70_optex.h).
// FUNCTION: STARFLEETOP 0x007198a0
nSwitch::tObject_007197c0::~tObject_007197c0()
{
	fn_00719ca0();
	( (fn_00719a70_optex&)field_00 ).fn_00719a70();
}
