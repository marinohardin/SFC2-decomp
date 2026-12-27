// Unit:      unsorted/fn_007197C0.cpp
// Functions: 0x007197c0 to 0x007198a0, 2 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)
#define INTERLOCKED_OUT_OF_LINE_DESTRUCTOR	// MATCH-ONLY: 0x005d8ee4, claimed in unsorted/fn_005D8000.cpp
#include "Common/Thread/ThreadState.h"
#include "unsorted/tObject_007197c0.h"

class fn_007134c0_Object;
fn_007134c0_Object* fn_007134c0();

// MATCH-ONLY: the cast undoes the placeholder type 0x007134c0 is declared with; what it returns is
// the switch's tThreadState (unsorted/fn_00713000.cpp).
// FUNCTION: STARFLEETOP 0x007197c0
nSwitch::tObject_007197c0::tObject_007197c0( int32u arg, int16 id, tConstSmartPtr<tRefCount> object ) :
	field_00( ( (tThreadState*)fn_007134c0() )->DefaultThreadObjectUse() ),
	field_74( NULL )
{
	fn_00719ad0( arg, id, object );
}
