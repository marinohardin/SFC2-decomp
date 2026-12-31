// Unit:      unsorted/fn_0070EE10.cpp
// Functions: 0x0070ee10 to 0x0070ef80, 12 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Thread/Optex.h"
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: a global of an unnamed class at 0x00c7fca5; its name is not known.
// FUNCTION: STARFLEETOP 0x0070ee30
// FUNCTION: STARFLEETOP 0x0070ee20
// FUNCTION: STARFLEETOP 0x0070ee10
fn_0074d41f_Object g_00c7fca5;






// HYPOTHESIS: a global of an unnamed class at 0x00c7fca4; its name is not known.
// FUNCTION: STARFLEETOP 0x0070ee70
// FUNCTION: STARFLEETOP 0x0070ee60
// FUNCTION: STARFLEETOP 0x0070ee50
fn_0074d8ad_Object g_00c7fca4;

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070ee80
inline void tOptex::SetSpinCount( int32u spinCount )
{
	if( fUse == tThreadState::kIgnoreThreadObject )
	{
		return;
	}

	if( fProccessorState == kMultiProccessor )
	{
		::InterlockedExchange( (long*) &fpSharedInfo->fSpinCount, spinCount );
	}
}

// FUNCTION: STARFLEETOP 0x0070eef0
void fn_0070eef0()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070ef00
void fn_0070ef00()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x0070ef10
void fn_0070ef10()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fca9; its name is not known.
// FUNCTION: STARFLEETOP 0x0070ef50
// FUNCTION: STARFLEETOP 0x0070ef40
// FUNCTION: STARFLEETOP 0x0070ef30
fn_0074d41f_Object g_00c7fca9;

// HYPOTHESIS: a global of an unnamed class at 0x00c7fca8; its name is not known.
// FUNCTION: STARFLEETOP 0x0070ef90
// FUNCTION: STARFLEETOP 0x0070ef80
// FUNCTION: STARFLEETOP 0x0070ef70
fn_0074d8ad_Object g_00c7fca8;

// MATCH-ONLY: never called; it makes VC6 emit SetSpinCount above, which is inline as in
// Common/Thread/Optex.inl.
void (tOptex::*fn_0070ee80_use)( int32u ) = &tOptex::SetSpinCount;
