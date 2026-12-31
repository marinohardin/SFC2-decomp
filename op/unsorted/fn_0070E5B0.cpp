// Unit:      unsorted/fn_0070E5B0.cpp
// Functions: 0x0070e5b0 to 0x0070e650, 5 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   sdk-release (harness/units.json)

#include "Common/Exceptions/InvalidAccess.h"
#include "unsorted/fn_0074d41f_Object.h"
#include "unsorted/fn_0074d8ad_Object.h"
#include <xiosbase>

extern "C" int atexit(void (*func)(void));
void fn_004bd431();

// HYPOTHESIS: a global of an unnamed class at 0x00c7fca1; its name is not known.
// FUNCTION: STARFLEETOP 0x0070e5b0
fn_0074d41f_Object g_00c7fca1;
// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x0070e5d0 is not defined in a unit yet.
void fn_0070e5d0();

// FUNCTION: STARFLEETOP 0x0070e5c0
void fn_0070e5c0()
{
	atexit(fn_0070e5d0);
}

// HYPOTHESIS: the object at 0x00c7fca1 is a std::ios_base::Init, the class whose destructor this calls.
// FUNCTION: STARFLEETOP 0x0070e5d0
void fn_0070e5d0()
{
	typedef std::ios_base::Init tInit;
	((tInit*)&g_00c7fca1)->~tInit();
}

// HYPOTHESIS: a global of an unnamed class at 0x00c7fca0; its name is not known.
// FUNCTION: STARFLEETOP 0x0070e610
// FUNCTION: STARFLEETOP 0x0070e600
// FUNCTION: STARFLEETOP 0x0070e5f0
fn_0074d8ad_Object g_00c7fca0;

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070e640
void fn_0070e640()
{
	atexit( fn_004bd431 );
}

namespace nException
{

// FUNCTION: STARFLEETOP 0x0070e650
tInvalidAccess::tInvalidAccess( const char* pDescription, const char* pFile, int32 lineNumber )
	: tBaseException( "Invalid access of a function ", pFile, lineNumber ),
	  fObject( pDescription )
{
}

};

// HYPOTHESIS: registers the empty destructor at 0x004bd431 for a global not identified.
// FUNCTION: STARFLEETOP 0x0070e6a0
void fn_0070e6a0()
{
	atexit( fn_004bd431 );
}
