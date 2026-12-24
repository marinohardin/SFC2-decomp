// Unit:      unsorted/fn_005D2000.cpp
// Functions: 0x005d212f to 0x005d23c3, 6 in op/UNITS.tsv
// Evidence:  page (functions with no unit or class evidence, by 4 KB page; original file unknown)
// Profile:   game-release (harness/units.json)

#include <sstream>
#include <string.h>

#include "Common/Thread/Optex.h"
#include "unsorted/tInfoCtlrS.h"

inline tOptex::tGuard::~tGuard()
{
	if( fNeedToLeave )
	{
		fOptex->Leave();
	}
}

// Answers a server query that has no keys to report: writes an empty text into the buffer.
// FUNCTION: STARFLEETOP 0x005d212f
void tInfoCtlrS::fn_005d212f( char* buffer, int length )
{
	tOptex::tGuard guard( &m198 );

	{
		std::stringstream stream;

		strncpy( buffer, stream.str().c_str(), min( length, stream.str().size() + 1 ) );
	}
	guard.Leave();
}

// Has the same body as the one above.
// FUNCTION: STARFLEETOP 0x005d2224
void tInfoCtlrS::fn_005d2224( char* buffer, int length )
{
	tOptex::tGuard guard( &m198 );

	{
		std::stringstream stream;

		strncpy( buffer, stream.str().c_str(), min( length, stream.str().size() + 1 ) );
	}
	guard.Leave();
}

extern "C" int atexit(void (*func)(void));

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005d239f
void fn_005d239f()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005d23ab
void fn_005d23ab()
{
	atexit(fn_004bd431);
}

// HYPOTHESIS: the atexit registration of a global; the destructor wrapper at 0x004bd431 is not defined in a unit yet.
void fn_004bd431();

// FUNCTION: STARFLEETOP 0x005d23b7
void fn_005d23b7()
{
	atexit(fn_004bd431);
}

#include "unsorted/tRelay.h"

#include "unsorted/fn_005d23c3_owner.h"




















// FUNCTION: STARFLEETOP 0x005d23c3
fn_005d23c3_owner::fn_005d23c3_owner()
	: field_d0( new fn_005d16fe_object )
{
}
